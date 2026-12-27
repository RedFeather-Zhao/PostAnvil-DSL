#pragma once

#include "operators.hpp"

namespace postanvil {

struct FuseOperator : SceneOperator {
	StrFunc source, destination;
	std::string left, right;
	std::vector<StatementFunc> link, reduce;

	FuseOperator() : SceneOperator(OperatorKind::OP_FUSE) {}

	// 按原始顺序枚举无序对，用并查集合并连通分量。
	std::vector<Scene::InstIdList> partition(EvaluationContext& ctx,
		const Scene::InstIdList& ids, const std::string& name) const {
		std::vector<std::size_t> parent(ids.size());
		std::iota(parent.begin(), parent.end(), 0);
		auto root = [&](std::size_t i) {
			while (i != parent[i]) {
				parent[i] = parent[parent[i]];
				i = parent[i];
			}
			return i;
		};
		for (std::size_t i = 0; i < ids.size(); ++i) {
			for (auto j = i + 1; j < ids.size(); ++j) {
				ctx.push_scope();
				ctx.define_var(left, ctx.bind_handle({ids[i], name}));
				ctx.define_var(right, ctx.bind_handle({ids[j], name}));
				run_block(ctx, link);
				detail::require_runtime_type(ctx.return_value, Type::T_BOOL, "CONNECT");
				if (ctx.return_value.as_bool()) {
					auto a = root(i), b = root(j);
					parent[std::max(a, b)] = std::min(a, b);
				}
			}
		}
		std::vector<Scene::InstIdList> groups(ids.size());
		for (std::size_t i = 0; i < ids.size(); ++i) groups[root(i)].push_back(ids[i]);
		return groups;
	}

	struct Draft {
		Instance box;
		Scene::InstIdList parents;
		std::optional<Mask> mask;
	};

	static Draft prepare(EvaluationContext& ctx) {
		Draft out{std::move(*ctx.emitted), ctx.members, {}};
		std::optional<double> track;
		for (auto id : ctx.members) {
			const auto& item = ctx.scene.inst_at(id);
			if (item.has_prop("YOLO_TRACK_ID")) {
				auto value = item.get_prop("YOLO_TRACK_ID").as_num();
				if (track && *track != value) throw PARuntimeError("Cannot fuse different track IDs");
				track = value;
			}
			if (ctx.union_mask) {
				if (out.mask) out.mask->merge(item.mask());
				else out.mask.emplace(item.mask());
			}
		}
		if (track) out.box.set_prop("YOLO_TRACK_ID", *track);
		return out;
	}

	void apply(EvaluationContext& ctx) const override {
		auto name = source(ctx);
		if (!ctx.scene.cls_exists(name)) return;
		auto dest = destination ? destination(ctx) : name;
		const auto ids = ctx.scene.cls_insts(name);
		std::vector<Draft> drafts;
		ctx.readonly_globals = true;
		ctx.selection_class = name;
		for (auto& group : partition(ctx, ids, name)) {
			if (group.size() < 2) continue;
			ctx.members = std::move(group);
			ctx.emitted.reset();
			ctx.push_scope();
			run_block(ctx, reduce);
			if (ctx.emitted) drafts.push_back(prepare(ctx));
		}
		ctx.members.clear();
		ctx.emitted.reset();
		ctx.readonly_globals = false;
		// 所有簇计算成功后再创建实体。保留未融合成员在原列表中的相对位置。
		std::unordered_map<InstId, InstId> replacement;
		for (auto& draft : drafts) {
			auto h = ctx.scene.inst_fuse(std::move(draft.box), draft.parents);
			if (draft.mask) ctx.scene.inst_set_mask(h, std::move(*draft.mask));
			if (destination) {
				if (dest != Scene::ALL_INST_CLASS) ctx.scene.cls_add_inst(dest, h);
			}
			else {
				for (auto id : draft.parents) replacement[id] = 0;
				replacement[draft.parents.front()] = h.id;
			}
		}
		if (!destination) {
			Scene::InstIdList result;
			for (auto id : ids) {
				auto it = replacement.find(id);
				if (it == replacement.end()) result.push_back(id);
				else if (it->second) result.push_back(it->second);
			}
			ctx.scene.cls_set_insts(name, std::move(result));
		}
	}
};

} // namespace postanvil

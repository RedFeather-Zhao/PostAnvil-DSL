#include "pch.h"

using namespace postanvil;
using postanvil::test::framework::Assert;

namespace {

template <typename Action>
void expect_different_scene_error(Action&& action)
{
	try {
		action();
	}
	catch (const PARuntimeError& error) {
		const std::string_view message = error.what();
		if (message.find("different Scene") == std::string_view::npos) {
			Assert::IsTrue(false, L"Expected a cross-Scene diagnostic");
		}
		return;
	}
	Assert::IsTrue(false, L"Expected PARuntimeError for a handle from another Scene");
}

} // namespace

PA_TEST(HandlesCarrySceneIdentityAcrossCopiesAndRejectForeignScenes)
{
	Scene original(Image{ 100, 100 });
	const auto original_handle = original.inst_add(Instance(0, 0, 10, 10, 0.1));
	const auto original_id = static_cast<double>(original_handle.id);
	original.cls_add_inst("person", original_handle);

	Scene other(Image{ 100, 100 });
	const auto other_handle = other.inst_add(Instance(0, 0, 10, 10, 0.9));
	other.cls_add_inst("person", other_handle);

	Assert::AreEqual(original_handle.id, other_handle.id);
	Assert::IsTrue(original_handle != other_handle);
	Assert::IsTrue(original_handle == original.inst_handle(original_id));

	const auto original_context = original.cls_inst_at("person", 1);
	const auto other_context = other.cls_inst_at("person", 1);
	Assert::IsTrue(original_context == original_handle);
	Assert::IsTrue(original_context != other_context);
	Assert::AreEqual(0.1, original.inst_prop(original_context, "CONF").as_num(), 1e-9);

	expect_different_scene_error([&] {
		(void)other.inst_prop(original_handle, "CONF");
	});
	expect_different_scene_error([&] {
		other.inst_set_prop(original_handle, "touched", Val(5.0));
	});
	expect_different_scene_error([&] {
		(void)other.cls_inst_index(original_context);
	});
	expect_different_scene_error([&] {
		(void)other.cls_add_inst("cross_class", original_handle);
	});
	Assert::IsTrue(!other.cls_exists("cross_class"));

	const InstanceHandle manual{ original_handle.id, "PERSON" };
	Assert::IsTrue(manual != original_handle);
	Assert::AreEqual(0.1, original.inst_prop(manual, "CONF").as_num(), 1e-9);

	Scene copy = original;
	Assert::IsTrue(copy.inst_handle(original_id) == original_handle);
	Assert::AreEqual(0.1, copy.inst_prop(original_handle, "CONF").as_num(), 1e-9);

	Scene assigned(Image{ 50, 50 });
	const auto stale_handle = assigned.inst_add(Instance(0, 0, 5, 5, 0.2));
	assigned = original;
	Assert::IsTrue(assigned.inst_handle(original_id) == original_handle);
	expect_different_scene_error([&] {
		(void)assigned.inst_prop(stale_handle, "CONF");
	});

	other.io_import("ANCHOR", original_handle);
	for (const auto expression : {
		"_IOU(anchor, _INST_ID(1))", "_IOF(anchor, _INST_ID(1))",
		"_IOS(anchor, _INST_ID(1))", "_INTER_AREA(anchor, _INST_ID(1))",
		"_DISTANCE(_INST_ID(1), anchor)", "_OVERLAPS(anchor, _INST_ID(1))",
		"_CONTAINS(anchor, _INST_ID(1))", "_NEARBY(anchor, _INST_ID(1), 1)" }) {
		const auto geometry = Compiler{}.compile(
			std::string("IMPORT INST anchor\nEXPORT ") + expression + " AS result");
		expect_different_scene_error([&] { (void)geometry.evaluate(other); });
	}

	const auto iou = Compiler{}.compile("IMPORT INST anchor\nEXPORT _IOU(anchor, _INST_ID(1)) AS score");
	other.io_import("ANCHOR", InstanceHandle{ other_handle.id, std::nullopt, {} });
	Assert::AreEqual(1.0, iou.evaluate(other).io_export("score").as_num(), 1e-9);

	original.io_import("ANCHOR", original_handle);
	Assert::AreEqual(1.0, iou.evaluate(original).io_export("score").as_num(), 1e-9);
	const auto program = Compiler{}.compile(R"(
IMPORT INST anchor
EXPORT anchor AS selected_anchor
)");
	const auto evaluated = program.evaluate(original);
	const auto exported = evaluated.io_export("selected_anchor").as_inst();
	Assert::IsTrue(exported == original_handle);
	Assert::AreEqual(0.1, evaluated.inst_prop(exported, "CONF").as_num(), 1e-9);

	const auto self_program = Compiler{}.compile(R"(
RULE ATTR "person" {
	self.saved_handle = self
}
)");
	const auto self_output = self_program.evaluate(original);
	const auto saved = self_output.inst_prop(
		self_output.inst_handle(original_id), "SAVED_HANDLE").as_inst();
	Assert::IsTrue(saved == original_handle);

	const auto loop_program = Compiler{}.compile(R"(
RULE FUNC first(cls: STR) -> INST {
	FOR obj IN cls {
		RETURN obj
	}
	RETURN self
}
EXPORT first("person") AS first_handle
)");
	const auto loop_output = loop_program.evaluate(original);
	Assert::IsTrue(loop_output.io_export("first_handle").as_inst() == original_handle);
}

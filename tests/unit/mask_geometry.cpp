#include "pch.h"

using namespace postanvil;
using postanvil::test::framework::Assert;

PA_TEST(MasksSurviveSelectionAndSceneCopies)
{
	Scene scene(Image{ 65, 1 });
	std::vector<std::uint8_t> pixels(65);
	pixels[0] = pixels[64] = 1;
	auto a = scene.inst_add(Instance(0, 0, 65, 1, 0.9));
	auto b = scene.inst_add(Instance(0, 0, 65, 1, 0.8));
	scene.inst_set_mask(a, Mask(65, 1, pixels));
	pixels[0] = 0;
	scene.inst_set_mask(b, Mask(65, 1, pixels));
	auto program = Compiler{}.compile(R"(
EXPORT _MASK_IOU(_INST_ID(1), _INST_ID(2)) AS overlap
RULE SELECT ALL_INST AS candidate {
    FOR prev IN @KEPT {
        IF _MASK_IOU(prev, candidate) > 0.4 { RETURN FALSE }
    }
    RETURN TRUE
}
)");
	auto out = program.evaluate(scene);
	Assert::AreEqual(0.5, out.io_export("overlap").as_num(), 1e-9);
	Assert::AreEqual<std::size_t>(1, out.cls_inst_count("ALL_INST"));
	Assert::IsTrue(&scene.inst_at(a.id).mask() == &out.inst_at(a.id).mask());
	out.inst_clear_mask(a);
	Assert::IsTrue(!out.inst_at(a.id).has_mask());
	Assert::IsTrue(scene.inst_at(a.id).mask().at(64, 0));
	Assert::AreEqual(32.5, scene.inst_at(a.id).mask().cx(), 1e-9);

	// 跨越第 64 位，第二张掩码新增一个像素并重复已有像素。
	pixels[0] = pixels[64] = 0;
	pixels[1] = 1;
	scene.inst_set_mask(a, Mask(65, 1, pixels));
	pixels[64] = 1;
	scene.inst_set_mask(b, Mask(65, 1, pixels));
	scene.cls_add_inst("person", a);
	scene.cls_add_inst("person", b);
	auto fused = Compiler{}.compile(R"(
RULE FUSE "person" REPLACE {
    CONNECT (a, b) { RETURN TRUE }
    REDUCE { EMIT BOX(0, 0, 65, 1, 0.9) MASK UNION }
}
)").evaluate(scene);
	const auto& combined = fused.inst_at(3).mask();
	Assert::AreEqual<std::size_t>(2, combined.area());
	Assert::AreEqual(33.0, combined.cx(), 1e-9);
	Assert::IsTrue(combined.at(64, 0) && !fused.inst_at(1).mask().at(64, 0));
	Assert::IsTrue(fused.inst_at(3).parents() == Scene::InstIdList{1, 2});
}

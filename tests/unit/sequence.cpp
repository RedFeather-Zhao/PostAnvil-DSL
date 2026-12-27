#include "pch.h"

using namespace postanvil;
using postanvil::test::framework::Assert;

PA_TEST(SessionRemembersBeforeFilteringAndRollsBackFailedSteps)
{
	auto program = Compiler{}.compile(R"(
REMEMBER obs FROM "person" KEEP 2 FIELDS (cx)
STATE NUM n = 0
NEXT n = n + 1
RULE FUNC matches(c: INST) -> BOOL {
    FOR old IN HISTORY(obs, 2) {
        RETURN old.cx == c.cx AND _AGE_MS(old) == 150
    }
    RETURN FALSE
}
RULE FILTER "person" { matches(self) }
EXPORT n AS previous
IMPORT BOOL required
)");
	Scene scene(Image{100, 100});
	scene.cls_add_inst("person", scene.inst_add(Instance(0, 0, 10, 10, 0.8)));
	Scene empty(Image{100, 100});
	empty.io_import("REQUIRED", true);
	auto left = program.session("left");
	auto right = program.session("right");
	auto fails = [](auto action) {
		try { action(); }
		catch (const PARuntimeError&) { return; }
		Assert::IsTrue(false);
	};
	fails([&] { (void)program.evaluate(empty); });
	auto bad = scene;
	scene.io_import("REQUIRED", true);
	auto first = left.step(scene, 1, 1000);
	Assert::IsTrue(first.cls_inst_count("person") == 0);
	first.inst_at(1).set_x1(55);
	(void)left.step(empty, 2, 51000);
	fails([&] { (void)left.step(bad, 3, 151000); });
	auto retry = left.step(scene, 3, 151000);
	Assert::AreEqual(2.0, retry.io_export("previous").as_num(), 1e-9);
	Assert::IsTrue(retry.cls_inst_count("person") == 1);
	Assert::IsTrue(right.step(scene, 3, 151000).cls_inst_count("person") == 0);
	fails([&] { (void)left.step(scene, 3, 151000); });
	fails([&] { (void)left.step(scene, 4, 1000); });
	auto resized = scene;
	resized.img_set(Image{200, 200});
	fails([&] { (void)left.step(resized, 4, 152000); });
	left.reset();
	Assert::AreEqual(0.0, left.step(resized, 1, 0).io_export("previous").as_num(), 1e-9);
}

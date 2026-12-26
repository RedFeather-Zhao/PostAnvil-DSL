#include "pch.h"

using namespace postanvil;
using postanvil::test::framework::Assert;

PA_TEST(PropertyNamesAreCaseInsensitiveInCoreApi)
{
	Scene scene(Image{ 200, 100 });
	const auto handle = scene.inst_add(Instance(10, 20, 30, 40, 0.75));
	scene.cls_add_inst("person", handle.id);

	scene.inst_set_prop(handle, "custom", Val(7.0));
	Assert::AreEqual(7.0, scene.inst_prop(handle, "Custom").as_num(), 1e-9);
	Assert::AreEqual(7.0, scene.inst_at(handle.id).get_prop("CUSTOM").as_num(), 1e-9);
	scene.inst_at(handle.id).set_prop("MixedProp", Val(true));
	Assert::IsTrue(scene.inst_at(handle.id).get_prop("mixedprop").as_bool());
	Assert::IsTrue(scene.inst_prop(handle, "MIXEDPROP").as_bool());

	const auto filter = Compiler{}.compile(
		"RULE FILTER \"person\" { self.custom == 7 AND self.MIXEDPROP }");
	Assert::AreEqual<std::size_t>(
		1, filter.evaluate(scene).cls_inst_count("PERSON"));

	scene.inst_set_prop(handle, "w", Val(33.0));
	Assert::AreEqual(33.0, scene.inst_at(handle.id).w(), 1e-9);
	Assert::AreEqual(33.0, scene.inst_prop(handle, "W").as_num(), 1e-9);

	bool rejected = false;
	try {
		scene.inst_set_prop(handle, "id", Val(99.0));
	}
	catch (const PARuntimeError&) {
		rejected = true;
	}
	Assert::IsTrue(rejected, L"read-only built-in property must reject lowercase writes");

	scene.cls_set_prop("person", "quality", Val(0.9));
	Assert::AreEqual(0.9, scene.cls_prop("Person", "QUALITY").as_num(), 1e-9);
	Assert::AreEqual(0.9, scene.cls_prop("person", "Quality").as_num(), 1e-9);
	const auto class_filter = Compiler{}.compile(
		"RULE FILTER \"person\" { \"person\".quality == 0.9 }");
	Assert::AreEqual<std::size_t>(
		1, class_filter.evaluate(scene).cls_inst_count("PERSON"));

	scene.inst_at(handle.id).del_prop("custom");
	rejected = false;
	try {
		(void)scene.inst_prop(handle, "CUSTOM");
	}
	catch (const PARuntimeError&) {
		rejected = true;
	}
	Assert::IsTrue(rejected, L"deleting a lowercase name must remove the uppercase key");

	Assert::AreEqual(200.0, scene.img_prop("w").as_num(), 1e-9);
	Assert::AreEqual(100.0, scene.img_prop("h").as_num(), 1e-9);
}

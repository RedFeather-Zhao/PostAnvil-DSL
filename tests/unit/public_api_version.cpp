#include "pch.h"

using namespace postanvil;
using postanvil::test::framework::Assert;

PA_TEST(PublicApiVersionAndFacade)
{
	Assert::AreEqual(std::string(POSTANVIL_TEST_PROJECT_VERSION), std::string(version()));

	Scene scene(Image{ 100, 100 });
	const auto first = scene.inst_add(Instance(0, 0, 10, 10, 0.8));
	const auto second = scene.inst_add(Instance(0, 0, 10, 10, 0.2));
	Assert::AreEqual(std::string("ALL_INST"), std::string(Scene::ALL_INST_CLASS));
	Assert::AreEqual<std::size_t>(2, scene.cls_inst_count(Scene::ALL_INST_CLASS));
	const auto class_names = scene.cls_names();
	Assert::IsTrue(
		std::ranges::find(class_names, std::string(Scene::ALL_INST_CLASS))
			== class_names.end());
	scene.cls_add_inst("person", first.id);
	scene.cls_add_inst("person", second.id);
	Assert::AreEqual<std::size_t>(2, scene.cls_inst_count("PERSON"));
	Assert::IsTrue(first.id < second.id);
}

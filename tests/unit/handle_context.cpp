#include "pch.h"
#include "Support.hpp"

using namespace postanvil;
using postanvil::test::framework::Assert;
using postanvil::test::native::make_confidence_scene;

PA_TEST(ClassNameAndIndexBelongToTheHandleContext)
{
	auto scene = make_confidence_scene("PERSON", { 0.9, 0.7 });
	const auto first = scene.cls_insts("PERSON")[0];
	const auto second = scene.cls_insts("PERSON")[1];
	scene.cls_set_insts("REVERSED", { second, first });

	Assert::AreEqual(std::string("PERSON"),
		scene.inst_prop(InstanceHandle{ first, "PERSON" }, "CLS").as_str());
	Assert::AreEqual(1.0,
		scene.inst_prop(InstanceHandle{ first, "PERSON" }, "INDEX").as_num());
	Assert::AreEqual(2.0,
		scene.inst_prop(InstanceHandle{ first, "REVERSED" }, "INDEX").as_num());
}

#include "pch.h"
#include "Support.hpp"

using namespace postanvil;
using postanvil::test::framework::Assert;
using postanvil::test::native::make_confidence_scene;

PA_TEST(SceneCopyOwnsIndependentInstances)
{
	auto original = make_confidence_scene("PERSON", { 0.9 });
	Scene copied = original;
	const auto id = original.cls_insts("PERSON")[0];

	Assert::IsTrue(&original.inst_at(id) != &copied.inst_at(id));
	copied.inst_at(id).set_conf(0.1);
	Assert::AreEqual(0.9, original.inst_at(id).conf(), 1e-9);
	Assert::AreEqual(0.1, copied.inst_at(id).conf(), 1e-9);
}

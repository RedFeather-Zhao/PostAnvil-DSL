#include "pch.h"

using namespace postanvil;
using postanvil::test::framework::Assert;

PA_TEST(DummyUsesIdZeroAndRealInstanceIdsAreSequential)
{
	Scene scene(Image{ 100, 100 });
	Assert::AreEqual(static_cast<InstId>(0), scene.inst_dummy().id());

	const auto person = scene.inst_add(Instance(0, 0, 10, 10, 0.9));
	const auto car = scene.inst_add(Instance(0, 0, 10, 10, 0.8));
	scene.cls_add_inst("person", person.id);
	scene.cls_add_inst("car", car.id);
	Assert::AreEqual(static_cast<InstId>(1), scene.inst_at(1).id());
	Assert::AreEqual(static_cast<InstId>(2), scene.inst_at(2).id());
	Assert::AreEqual(static_cast<std::size_t>(2), scene.inst_count());
	Assert::IsTrue(!scene.inst_exists(0));
	Assert::IsTrue(!scene.inst_exists(99));
}

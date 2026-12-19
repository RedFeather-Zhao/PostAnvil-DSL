#pragma once

#include "pch.h"

namespace postanvil::test::native {

inline Scene make_confidence_scene(
	std::string_view cls_name,
	std::initializer_list<double> confidences)
{
	Scene scene(Image{ 200, 200 });
	for (const double confidence : confidences) {
		const auto handle = scene.inst_add(Instance(0, 0, 10, 10, confidence));
		scene.cls_add_inst(cls_name, handle.id);
	}
	return scene;
}

} // namespace postanvil::test::native

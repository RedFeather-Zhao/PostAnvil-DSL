import postanvil


source = """
IMPORT INST anchor
RULE FILTER @ALL_CLASS {
    self.conf >= 0.5
}
EXPORT anchor AS selected_anchor
"""

scene = postanvil.Scene(postanvil.Image(100, 100))
anchor = scene.inst_add(postanvil.Instance(0, 0, 10, 10, 0.8))
second = scene.inst_add(postanvil.Instance(0, 0, 10, 10, 0.2))
scene.cls_add_inst("person", anchor)
scene.cls_add_inst("person", second)
scene.io_import("anchor", anchor)

assert anchor.id == 1
assert anchor.cls_name is None
assert postanvil.ALL_INST == "ALL_INST"
assert scene.all_inst_count == 2
assert scene.all_inst_ids() == [anchor.id, second.id]
assert [instance.id for instance in scene.all_instances()] == [anchor.id, second.id]
assert [handle.cls_name for handle in scene.all_inst_handles()] == ["ALL_INST", "ALL_INST"]
assert postanvil.ALL_INST not in scene.cls_names()
assert scene.cls_add_inst("selected", anchor)
assert not scene.cls_add_inst("selected", anchor)
assert scene.cls_insts("selected") == [anchor.id]
assert scene.cls_instances("selected")[0].id == anchor.id
assert scene.cls_handles("selected")[0].cls_name == "SELECTED"
assert "SELECTED" in scene.cls_names()

by_id = scene.inst_handle(anchor.id)
assert by_id.cls_name is None
scene.inst_set_prop(by_id, "reviewed", True)
assert scene.inst_prop(by_id, "reviewed") is True
scene.inst_at(anchor.id).set_property("directProp", 3.0)
assert scene.inst_at(anchor.id).get_property("DIRECTPROP") == 3.0
class_scene = postanvil.compile('''
RULE ATTR "person" {
    "person".quality = 0.8
}
''').evaluate(scene)
assert class_scene.cls_prop("Person", "quality") == 0.8

result = postanvil.compile(source).evaluate(scene)

assert result.cls_inst_count("PERSON") == 1
assert result.all_inst_count == 2
assert result.inst_count == 2
assert result.io_export("selected_anchor") == anchor
assert result.inst_prop(result.cls_inst_at("person", 1), "cls") == "PERSON"

# IMPORT ANY is a dynamic contract: the host value is accepted and keeps its
# concrete runtime type.
any_scene = postanvil.Scene(postanvil.Image(20, 20))
any_scene.io_import("VALUE", 2.5)
any_result = postanvil.compile("""
IMPORT ANY value
EXPORT value AS echoed
""").evaluate(any_scene)
assert any_result.io_export("echoed") == 2.5

# Built-in properties have static types: using NUM self.conf as a condition
# must fail while compiling, before any Scene is evaluated.
try:
    postanvil.compile("""
RULE FILTER @ALL_CLASS {
    self.conf
}
""")
except postanvil.PACompileError as error:
    assert error.kind == postanvil.CompileErrorKind.SEMANTIC
    assert "got NUM" in str(error)
else:
    raise AssertionError("NUM self.conf must be rejected at compile time")

# A concrete declaration is enforced at runtime when fed a static ANY value.
# Python must receive the native PARuntimeError, not a binding crash.
typed_return = postanvil.compile("""
RULE FUNC bad(value: ANY) -> NUM {
    RETURN value
}
EXPORT bad("oops") AS value
""")
try:
    typed_return.evaluate(any_scene)
except postanvil.PARuntimeError as error:
    assert "Return value of function 'BAD'" in str(error)
    assert "expected NUM, got STR" in str(error)
else:
    raise AssertionError("Typed return contract must reject a STR actual value")

# BOOL contexts accept an ANY value only when its runtime type is BOOL.
strict_bool = postanvil.compile("""
RULE FUNC identity(value: ANY) -> ANY {
    RETURN value
}
RULE FILTER "person" {
    identity(self.conf)
}
""")
strict_scene = postanvil.Scene(postanvil.Image(20, 20))
strict_scene.cls_add_inst(
    "person",
    strict_scene.inst_add(postanvil.Instance(0, 0, 10, 10, 0.8)),
)
try:
    strict_bool.evaluate(strict_scene)
except postanvil.PARuntimeError as error:
    assert "Bool expression type mismatch" in str(error)
    assert "expected BOOL, got NUM" in str(error)
else:
    raise AssertionError("ANY must not bypass BOOL checking with a NUM value")

print(f"PostAnvil {postanvil.__version__}: Python smoke test passed")

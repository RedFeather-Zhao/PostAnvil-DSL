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

# Handles use Python's rich comparison protocol and are hashable. Equality is
# based on the Scene lineage and id; cls_name is only an access context.
assert (anchor == None) is False
assert (anchor != None) is True
assert (None == anchor) is False
assert (anchor == 1) is False
assert (anchor == "1") is False
assert anchor in {anchor}
assert anchor in [None, anchor]
assert hash(anchor) == hash(scene.inst_handle(anchor.id))
assert result.cls_inst_at("person", 1) == result.all_inst_handles()[0]
assert hash(result.cls_inst_at("person", 1)) == hash(result.all_inst_handles()[0])


def expect_runtime_error(action, text):
    try:
        action()
    except postanvil.PARuntimeError as error:
        assert text in str(error), str(error)
    else:
        raise AssertionError(f"Expected PARuntimeError containing {text!r}")


foreign_scene = postanvil.Scene(postanvil.Image(100, 100))
foreign = foreign_scene.inst_add(postanvil.Instance(0, 0, 10, 10, 0.9))
foreign_scene.cls_add_inst("person", foreign)

assert anchor.id == foreign.id
assert anchor != foreign
assert len({anchor, foreign}) == 2
expect_runtime_error(lambda: foreign_scene.inst_prop(anchor, "conf"), "different Scene")
expect_runtime_error(lambda: foreign_scene.inst_set_prop(anchor, "touched", 5.0),
                     "different Scene")
expect_runtime_error(lambda: foreign_scene.cls_inst_index(
    scene.cls_inst_at("person", 1)), "different Scene")
expect_runtime_error(lambda: foreign_scene.cls_add_inst("cross_class", anchor),
                     "different Scene")
assert "CROSS_CLASS" not in foreign_scene.cls_names()

foreign_scene.io_import("FOREIGN", anchor)
cross_program = postanvil.compile("""
IMPORT INST foreign
EXPORT foreign.conf AS conf
""")
expect_runtime_error(lambda: cross_program.evaluate(foreign_scene), "different Scene")

for expression in ("_IOU(foreign, _INST_ID(1))", "_DISTANCE(_INST_ID(1), foreign)"):
    geometry = postanvil.compile(f"IMPORT INST foreign\nEXPORT {expression} AS result")
    expect_runtime_error(lambda: geometry.evaluate(foreign_scene), "different Scene")

scene.cls_set_prop("person", "Quality", 0.7)
assert scene.cls_prop("PERSON", "quality") == 0.7
expect_runtime_error(lambda: scene.cls_set_prop("absent", "CouNt", 42), "read-only")
assert not scene.cls_exists("absent")

numeric = postanvil.Scene(postanvil.Image(10, 10))
numeric.inst_add(postanvil.Instance(0, 0, 1, 1, 0.9))
numeric.io_import("v", float("nan"))
for expression, message in [
    ("v > 0", "NaN"), ("0 > v", "NaN"),
    ("_CLAMP(0.5, v, 1)", "finite"), ("_CLAMP(0.5, 0, v)", "finite"),
    ("_NEARBY(_INST_ID(1), _INST_ID(1), v)", "finite"),
]:
    check = postanvil.compile(f"IMPORT NUM v\nEXPORT {expression} AS result")
    expect_runtime_error(lambda: check.evaluate(numeric), message)

single_sort = postanvil.compile("IMPORT NUM v\nRULE SORT ALL_INST { v ASC }")
expect_runtime_error(lambda: single_sort.evaluate(numeric), "NaN")
numeric.io_import("v", float("inf"))
for expression in ("_CLAMP(v, 0, 1)", "_NEARBY(_INST_ID(1), _INST_ID(1), v)"):
    check = postanvil.compile(f"IMPORT NUM v\nEXPORT {expression} AS result")
    expect_runtime_error(lambda: check.evaluate(numeric), "finite")
assert postanvil.compile("IMPORT NUM v\nEXPORT v == v AS same").evaluate(numeric).io_export("same")

# Handles produced by `self` and FOR loop variables also carry the Scene lineage.
self_output = postanvil.compile("""
RULE ATTR "person" {
    self.saved_handle = self
}
""").evaluate(scene)
assert self_output.inst_prop(
    self_output.inst_handle(anchor.id), "SAVED_HANDLE") == anchor

loop_output = postanvil.compile("""
RULE FUNC first(cls: STR) -> INST {
    FOR obj IN cls {
        RETURN obj
    }
    RETURN self
}
EXPORT first("person") AS first_handle
""").evaluate(scene)
assert loop_output.io_export("first_handle") == anchor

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

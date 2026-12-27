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

seg = postanvil.Scene(postanvil.Image(2, 2))
a, b = [seg.inst_add(postanvil.Instance(0, 0, 2, 2, 0.8)) for _ in range(2)]
seg.inst_set_mask(a, 2, 2, bytes([1, 1, 0, 0]))
seg.inst_set_mask(b, 2, 2, bytes([1, 0, 0, 0]))
assert seg.inst_at(a.id).mask_bytes() == bytes([1, 1, 0, 0])
expect_runtime_error(lambda: seg.inst_set_mask(a, 2, 1, bytes(2)), "dimensions")
expect_runtime_error(lambda: seg.inst_set_mask(a, 2, 2, bytes([0, 2, 1, 0])), "binary")
expect_runtime_error(lambda: seg.inst_clear_mask(foreign), "different Scene")
expect_runtime_error(lambda: seg.inst_set_prop(a, "MASK_AREA", 3), "read-only")
seg.io_import("bad", foreign)
expect_runtime_error(lambda: postanvil.compile(
    "IMPORT INST bad\nEXPORT _MASK_IOU(bad, _INST_ID(1)) AS z"
).evaluate(seg), "different Scene")
mask_output = postanvil.compile("""
INST a = _INST_ID(1)
INST b = _INST_ID(2)
EXPORT _MASK_IOF(a,b) AS iof, _MASK_IOS(a,b) AS ios
EXPORT _MASK_INTER_AREA(a,b) AS intersection
EXPORT _MASK_AT(a,1,0) AND _MASK_CONTAINS(b,a) AND _MASK_OVERLAPS(a,b) AS relations
RULE SELECT ALL_INST AS c {
    FOR prev IN @KEPT {
        IF _MASK_IOU(c,prev) > 0.4 { RETURN FALSE }
    }
    RETURN c.has_mask AND c.mask_fill > 0
}
""").evaluate(seg)
assert mask_output.io_export("iof") == 0.5
assert mask_output.io_export("ios") == mask_output.io_export("intersection") == 1
assert mask_output.io_export("relations")
assert mask_output.all_inst_ids() == [1]
assert mask_output.inst_prop(a, "mask_arean") == 0.5
mask_output.inst_clear_mask(a)
assert not mask_output.inst_at(a.id).has_mask and seg.inst_at(a.id).has_mask

fuse = postanvil.compile("""
RULE FUSE "person" REPLACE {
    CONNECT (a,b) { RETURN TRUE }
    REDUCE { EMIT BOX(0,0,10,10,0.5) }
}
""")
original = postanvil.Scene(postanvil.Image(20, 20))
for x in [0, 2]:
    original.cls_add_inst("person", original.inst_add(postanvil.Instance(x, 0, 10, 10, 0.8)))
one, two = fuse.evaluate(original), fuse.evaluate(original)
assert one.inst_at(3).parents == [1, 2]
assert one.inst_handle(1) == two.inst_handle(1)
assert len({one.inst_handle(3), two.inst_handle(3)}) == 2
expect_runtime_error(lambda: one.inst_prop(two.inst_handle(3), "conf"), "different Scene branch")
assert one.inst_prop(original.inst_handle(1), "conf") == 0.8

camera = postanvil.compile("""
STATE NUM n = 0
NEXT n = n + 1
REMEMBER seen FROM "person" KEEP 1 FIELDS (cx)
RULE FUNC last_x() -> NUM {
    FOR row IN HISTORY(seen, 1) { RETURN row.cx }
    RETURN -1
}
EXPORT n AS previous, last_x() AS x
""").session("left")
assert camera.stream_id == "left"
empty = postanvil.Scene(postanvil.Image(20, 20))
assert camera.step(original, 10, 100).io_export("x") == -1
expect_runtime_error(lambda: camera.step(empty, 10, 110), "Out of order")
assert camera.step(empty, 12, 150).io_export("x") == 5
assert camera.step(original, 13, 200).io_export("x") == -1
camera.reset()
assert camera.step(empty, 1, 0).io_export("previous") == 0
for script in ["STATE NUM n = 0\nNEXT n = obj.score",
               'REMEMBER people FROM "person" KEEP 1 FIELDS (score: NUM)']:
    original.inst_set_prop(original.inst_handle(1), "score", float("nan"))
    source = "INST obj = _INST_ID(1)\n" + script
    stream = postanvil.compile(source).session()
    expect_runtime_error(lambda: stream.step(original, 1, 0), "finite")
    original.inst_set_prop(original.inst_handle(1), "score", 1.0)
    original.inst_set_prop(original.inst_handle(2), "score", 2.0)
    stream.step(original, 1, 0)

print(f"PostAnvil {postanvil.__version__}: Python smoke test passed")

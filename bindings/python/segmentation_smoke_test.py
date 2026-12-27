"""Optional integration test using real Ultralytics objects, without model downloads."""

import numpy as np
import torch
from ultralytics.engine.results import Results

import postanvil


def make_result():
    # All boxes coincide. Only masks 0 and 2 overlap.
    return Results(
        orig_img=np.zeros((2, 4, 3), dtype=np.uint8),
        path="test.jpg",
        names={0: "person"},
        boxes=torch.tensor([[0, 0, 4, 2, 10, 0.6, 0],
                            [0, 0, 4, 2, 11, 0.8, 0],
                            [0, 0, 4, 2, 12, 0.9, 0]]),
        masks=torch.tensor([[[1, 1, 0, 0], [0, 0, 0, 0]],
                            [[0, 0, 1, 1], [0, 0, 0, 0]],
                            [[1, 1, 0, 0], [1, 0, 0, 0]]], dtype=torch.uint8),
    )


program = postanvil.compile("""
RULE SORT @ALL_CLASS { self.conf DESC }
RULE SELECT @ALL_CLASS AS candidate {
    FOR prev IN @KEPT {
        IF _MASK_IOU(candidate, prev) > 0.5 { RETURN FALSE }
    }
    RETURN TRUE
}
""")
result = make_result()
source = result.masks.data.clone()
postanvil.apply_ultralytics(program, result)
assert result.boxes.id.tolist() == [12, 11]
assert torch.equal(result.masks.data, source[[2, 1]])
assert result.masks.data.dtype == source.dtype
assert result.masks.data.device == source.device

postanvil.apply_ultralytics(postanvil.compile("RULE FILTER @ALL_CLASS { FALSE }"), result)
assert tuple(result.boxes.data.shape) == (0, 7)
assert tuple(result.masks.data.shape) == (0, 2, 4)
assert postanvil.from_ultralytics(result).inst_count == 0

bad = make_result()
bad.masks.data = bad.masks.data[:, :, :2]
try:
    postanvil.apply_ultralytics(program, bad)
except ValueError as error:
    assert "retina_masks" in str(error)
else:
    raise AssertionError("Mismatched resolution accepted")
assert bad.boxes.id.tolist() == [10, 11, 12]
fuse = postanvil.compile("""
RULE GROUP "review" FROM "person" { TRUE }
RULE FUSE "person" REPLACE {
    CONNECT (a,b) { RETURN TRUE }
    REDUCE { EMIT BOX(0,0,4,2,0.9) MASK UNION }
}
""")
result = make_result()
try:
    postanvil.apply_ultralytics(fuse, result)
except postanvil.PARuntimeError as error:
    assert "different track IDs" in str(error)
else:
    raise AssertionError("Merged distinct tracks")
assert result.boxes.id.tolist() == [10, 11, 12]
result.update(boxes=result.boxes.data[:, [0, 1, 2, 3, 5, 6]])
scene = fuse.evaluate(postanvil.from_ultralytics(result))
merged = scene.inst_handle(4)
assert scene.inst_prop(merged, "MASK_AREA") == 5
assert scene.inst_prop(merged, "MASK_CX") == 1.7
assert scene.inst_prop(merged, "MASK_CY") == 0.7
assert scene.cls_inst_count("review") == 3
postanvil.apply_ultralytics(fuse, result, classes=["person"])
assert tuple(result.boxes.data.shape) == (1, 6)
assert torch.equal(result.masks.data, source.amax(dim=0, keepdim=True))
print("Ultralytics segmentation smoke test passed")

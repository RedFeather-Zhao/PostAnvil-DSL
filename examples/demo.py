"""无需模型权重，用三个重叠框和三帧视频演示 0.9 的规则。"""

from pathlib import Path

import postanvil as pa


def program(name):
    return pa.compile(Path(__file__).with_name(name + ".pa").read_text(encoding="utf-8"))


def main():
    scene = pa.Scene(pa.Image(100, 100))
    for x, score in [(0, 0.90), (2, 0.85), (4, 0.80)]:
        box = pa.Instance(x, 0, 10, 10, score)
        scene.cls_add_inst("person", scene.inst_add(box))

    selected = program("soft_nms").evaluate(scene)
    print("降低重复框的分数后，留下的框编号为", selected.cls_insts("person"))
    merged = program("fuse_boxes").evaluate(scene).cls_instances("person")[0]
    print(f"把 {merged.parents} 合成一个框，左边界 x = {merged.x:.2f}，置信度 = {merged.confidence:.2f}")

    camera = program("stable_tracks").session("front")
    for index, track in enumerate([42, None, 42]):
        frame = pa.Scene(pa.Image(100, 100))
        if track is not None:
            box = pa.Instance(10, 10, 20, 20, 0.95)
            box.set_property("YOLO_TRACK_ID", track)
            frame.cls_add_inst("person", frame.inst_add(box))
        output = camera.step(frame, index, index * 40000)
        print(f"第 {index + 1} 帧，跟踪编号 {track}，显示 {output.cls_inst_count('person')} 人")


if __name__ == "__main__":
    main()

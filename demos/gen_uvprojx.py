# -*- coding: utf-8 -*-
"""从 lib/template/project.uvprojx 提取 <Target> 模板，按 manifest.py 为每个示例生成独立 Keil 工程。

产物形态（比“单工程多 Target”更稳：各工程对象/产物目录天然隔离，命令行构建无同名源冲突）：
    projects/<name>/<name>.uvprojx
 每组文件/包含路径均以各自工程文件所在目录为基准（os.path.relpath）。

用法:  python gen_uvprojx.py
"""
import copy
import glob
import os
import sys
import xml.etree.ElementTree as ET

STUDY = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(STUDY, "lib")                     # 包内自包含依赖根
TPL = os.path.join(STUDY, "lib", "template", "project.uvprojx")
OUT_DIR = os.path.join(STUDY, "projects")

SPL_C = sorted(os.path.basename(p) for p in glob.glob(os.path.join(ROOT, "Drivers", "src", "*.c")))

BSP_C = ["delay.c", "gpio.c", "uart.c", "stm32f10x_it.c"]
FREERTOS_SRC = ["croutine.c", "event_groups.c", "list.c", "queue.c",
                "stream_buffer.c", "tasks.c", "timers.c"]


def rel(proj_dir, abs_path):
    """工程文件相对路径（反斜杠风格）"""
    return os.path.relpath(abs_path, proj_dir).replace("/", "\\")


def file_el(fname, fpath, ftype):
    fe = ET.Element("File")
    ET.SubElement(fe, "FileName").text = fname
    ET.SubElement(fe, "FileType").text = str(ftype)
    ET.SubElement(fe, "FilePath").text = fpath
    return fe


def make_group(ename, items):
    g = ET.Element("Group")
    ET.SubElement(g, "GroupName").text = ename
    fs = ET.SubElement(g, "Files")
    for fname, fpath, ftype in items:
        fs.append(file_el(fname, fpath, ftype))
    return g


def build_groups(cfg, proj_dir):
    groups = []
    bsp_items = [(c, rel(proj_dir, os.path.join(STUDY, "bsp", c)), 1) for c in BSP_C]
    for c in cfg.get("extra_bsp", []):
        bsp_items.append((os.path.basename(c), rel(proj_dir, os.path.join(STUDY, c)), 1))
    groups.append(make_group("bsp", bsp_items))

    app_items = []
    for c in cfg["app_files"]:
        app_items.append((os.path.basename(c),
                          rel(proj_dir, os.path.join(STUDY, c.replace("\\", os.sep))), 1))
    groups.append(make_group("app", app_items))

    sys_items = [
        ("startup_stm32f10x_hd.s",
         rel(proj_dir, os.path.join(ROOT, "Device", "STM32F103VE",
                                    "startup_stm32f10x_hd.s")), 2),
        ("system_stm32f10x.c",
         rel(proj_dir, os.path.join(ROOT, "Device", "STM32F103VE",
                                    "system_stm32f10x.c")), 1),
    ]
    groups.append(make_group("Startup", sys_items))

    spl_items = [(c, rel(proj_dir, os.path.join(ROOT, "Drivers", "src", c)), 1) for c in SPL_C]
    groups.append(make_group("Drivers/SPL", spl_items))

    if cfg.get("freertos"):
        fr_items = [(c, rel(proj_dir, os.path.join(ROOT, "FreeRTOS", "src", c)), 1)
                    for c in FREERTOS_SRC]
        fr_items.append(("port.c", rel(proj_dir, os.path.join(
            ROOT, "FreeRTOS", "port", "RVDS", "ARM_CM3", "port.c")), 1))
        fr_items.append(("heap_4.c", rel(proj_dir, os.path.join(
            ROOT, "FreeRTOS", "port", "MemMang", "heap_4.c")), 1))
        groups.append(make_group("FreeRTOS", fr_items))
    return groups


def inc_path_for(cfg, proj_dir):
    dirs = [os.path.join(STUDY, "bsp", "inc"),
            os.path.join(STUDY, "bsp", "inc", "cmsis"),
            os.path.join(ROOT, "Drivers", "inc")]
    if cfg.get("freertos"):
        dirs += [os.path.join(ROOT, "FreeRTOS", "include"),
                 os.path.join(ROOT, "FreeRTOS", "port", "RVDS", "ARM_CM3"),
                 os.path.join(ROOT, "FreeRTOS", "port", "MemMang")]
    return ";".join(rel(proj_dir, d) for d in dirs)


def main():
    sys.path.insert(0, STUDY)
    from manifest import TARGETS  # noqa: E402

    tree = ET.parse(TPL)
    root = tree.getroot()
    tpl = root.find("Targets/Target")
    if tpl is None:
        print("template Target not found"); sys.exit(1)

    for tag in ("RTE", "LayerInfo"):
        node = root.find(tag)
        if node is not None:
            root.remove(node)

    tg_root = root.find("Targets")

    for cfg in TARGETS:
        name = cfg["name"]
        proj_dir = os.path.join(OUT_DIR, name)
        os.makedirs(proj_dir, exist_ok=True)

        el = copy.deepcopy(tpl)
        el.find("TargetName").text = name
        to = el.find("TargetOption")
        tco = to.find("TargetCommonOption")
        tco.find("OutputName").text = name
        # 输出落在各工程自己的 Objects/Listings 子目录（与整机默认一致）
        tco.find("OutputDirectory").text = ".\\Objects\\"
        tco.find("ListingPath").text = ".\\Listings\\"

        cvc = to.find("TargetArmAds/Cads/VariousControls")
        cvc.find("Define").text = "USE_STDPERIPH_DRIVER,STM32F10X_HD"
        cvc.find("IncludePath").text = inc_path_for(cfg, proj_dir)

        gr = el.find("Groups")
        for g in list(gr):
            gr.remove(g)
        for g in build_groups(cfg, proj_dir):
            gr.append(g)

        tg_root.remove(tpl)          # 模板仅一个 Target，取出
        tg_root.append(el)

        out = os.path.join(proj_dir, name + ".uvprojx")
        ET.indent(root, space="  ")
        tree.write(out, encoding="utf-8", xml_declaration=True)
        print("generated:", os.path.relpath(out, STUDY))

        # 还原，供下一个 target 使用
        tg_root.remove(el)
        tg_root.append(tpl)


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Separate the stale descriptor from the hosted file layers.
Part of aros-crt, MIT licensed.  See README.md.

usage: run.py PAIR EVIDENCE_DIR [--repeat N] [--only TEXT]

Crosses root file system (overlay, full copy) with output device (SYS:, RAM:)
and with a retaining library and a control.  Makes ONE full copy of the pair's
guest in .work/tmp-output-layer, reused by every copy run and restored with
rsync between them.  Everything there is removed when the program ends, also on
failure, Ctrl-C or SIGTERM; a leftover of a killed run is removed at the next
start.  The pair is only read.  Only serial logs go to EVIDENCE_DIR.
"""
import argparse, os, re, shutil, signal, socket, subprocess, sys, threading, time
from pathlib import Path

HERE = Path(__file__).resolve().parent
WORK = HERE.parents[3] / ".work"
TEMP = WORK / "tmp-output-layer"
PROGRAMS = "nest=P0,{a} nest=A,{a},hold={lib} nest=B1,{a} nest=B2,{a}"
DUMP = " dump=P0 dump=A dump=B1 dump=B2"
LIBS = {"freetype2": "freetype2.library", "expat": "expat.library", "control": "asl.library"}
live, lock, stop = set(), threading.Lock(), threading.Event()


def remove():
    """Delete TEMP, and nothing else."""
    assert TEMP.name == "tmp-output-layer" and TEMP.parent == WORK and not TEMP.is_symlink()
    if TEMP.exists():
        for path, dirs, _ in os.walk(TEMP):     # overlay leaves mode 000 directories
            for d in dirs:
                p = os.path.join(path, d)
                if not os.path.islink(p):
                    os.chmod(p, 0o700)
        shutil.rmtree(TEMP)


def used(path):
    return int(subprocess.run(["du", "-sk", path], capture_output=True, text=True).stdout.split()[0]) // 1024


def kill(process):
    try:
        os.killpg(process.pid, signal.SIGKILL)
    except ProcessLookupError:
        pass
    process.wait()


def start(*args, **kw):
    with lock:
        if stop.is_set():
            raise InterruptedError("stopping")
        process = subprocess.Popen(*args, start_new_session=True, **kw)
        live.add(process)
    return process


def boot(kind, name, script, guest, display, evidence, limit):
    base = TEMP / kind
    if kind == "copy":
        subprocess.run(["rsync", "-a", "--delete", "--exclude=/big.bin", f"{guest}/", f"{base}/"], check=True)
        target, root, command = base, base, []
    else:
        cell = TEMP / "cells" / name
        target, root = cell / "inputs", cell / "merged"
        for d in ("inputs", "upper", "work", "merged"):
            (cell / d).mkdir(parents=True)
        os.link(TEMP / "big.bin", target / "big.bin")
        command = ["unshare", "--user", "--map-current-user", "--keep-caps", "--mount", "sh", "-euc",
                   'mount -t overlay overlay -o "lowerdir=$1/inputs:$2,upperdir=$1/upper,workdir=$1/work" "$1/merged"'
                   '; cd "$1/merged"; exec boot/linux/AROSBootstrap', "sh", str(cell), str(guest)]
    for d in ("C", "S", "out"):
        (target / d).mkdir(exist_ok=True)
    shutil.copy2(TEMP / "outprobe", target / "C/outprobe")
    (target / "S/run").write_text(f"FailAt 30\nMakeDir RAM:out\n{script}\noutprobe END\nShutdown\n")
    (target / "S/User-Startup").write_text("Run >NIL: Execute S:run\n")
    log = evidence / f"{name}.serial.log"
    began = time.time()
    with log.open("wb") as out:
        process = start(command or ["boot/linux/AROSBootstrap"], cwd=root if not command else TEMP, stdout=out,
                        stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL, env={**os.environ, "DISPLAY": display})
        result = "TIMEOUT"
        while time.time() - began < limit:
            text = log.read_bytes()
            if b"@R0 state tag=END" in text:
                result = "complete"
            elif b"crashed: alert" in text or b"Trap signal" in text:
                result = "CRASH"
            if result != "TIMEOUT" or process.poll() is not None:
                time.sleep(0.3)
                break
            time.sleep(0.1)
        kill(process)
    with log.open("ab") as out:
        out.write(f"\n@HOST result={result} seconds={time.time() - began:.1f}\n".encode())
    if kind == "overlay":
        for d in ("work",):
            for p in (cell / d).iterdir():
                os.chmod(p, 0o700)
        shutil.rmtree(cell)


def queue(kind, jobs, guest, evidence, errors):
    number = {"overlay": 150, "copy": 151}[kind]
    if os.path.exists(f"/tmp/.X{number}-lock"):
        errors.append(f"{kind}: X display {number} is in use")
        return
    server = start(["Xvfb", f":{number}", "-screen", "0", "1280x1024x24", "-noreset", "-nolisten", "tcp"],
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    display = f":{number}"
    try:
        for _ in range(100):            # until it accepts connections
            with socket.socket(socket.AF_UNIX) as s:
                if s.connect_ex(f"\0/tmp/.X11-unix/X{number}") == 0:
                    break
            time.sleep(0.1)
        else:
            raise TimeoutError("Xvfb did not start")
        for name, script, limit in jobs:
            if stop.is_set():
                break
            boot(kind, name, script, guest, display, evidence, limit)
    except Exception as error:      # reported by main
        errors.append(f"{kind}: {error!r}")
    finally:
        server.terminate()
        server.wait()


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("pair", type=Path)
    parser.add_argument("evidence", type=Path)
    parser.add_argument("--repeat", type=int, default=5)
    parser.add_argument("--only", default="")
    args = parser.parse_args()
    pair, evidence = args.pair.resolve(strict=True), args.evidence.resolve()
    guest = pair / "guest"
    evidence.mkdir(parents=True)
    signal.signal(signal.SIGTERM, lambda *_: sys.exit(143))
    signal.signal(signal.SIGHUP, lambda *_: sys.exit(129))
    remove()
    free = shutil.disk_usage(WORK).free // 2**20
    need = used(guest) + 400
    print(f"free {free} MiB, need about {need} MiB", flush=True)
    if free < need + 50 * 1024:
        sys.exit("less than 50 GiB would stay free")
    errors, threads = [], []
    try:
        TEMP.mkdir()
        subprocess.run([pair / "bin/x86_64-aros-gcc", "-O2", "-Wall", "-Wextra", "-Werror",
                        HERE / "outprobe.c", "-o", TEMP / "outprobe"], check=True)
        with (TEMP / "big.bin").open("wb") as big:      # the size of a small model
            for _ in range(100):
                big.write(os.urandom(2**20))
        queues = {"overlay": [], "copy": []}
        for n in range(1, args.repeat + 1):
            for kind, jobs in queues.items():
                for lib, file in LIBS.items():
                    for device in ("SYS", "RAM"):
                        actions = PROGRAMS.format(a="dos,stdio", lib=file)
                        jobs.append((f"output-{lib}-{kind}-{device}-{n}",
                                     f"outprobe D dir={device}:out/ {actions}{DUMP} >{device}:out/D.txt", 25))
                    if n <= 3 and lib != "expat":
                        # No write at all: only the handles and one large file.
                        actions = f"nest=P0 nest=A,hold={file} nest=B1,open=SYS:big.bin nest=B2"
                        jobs.append((f"bigfile-{lib}-{kind}-RAM-{n}",
                                     f"outprobe D dir=RAM:out/ {actions} >RAM:out/D.txt", 20))
        for kind in queues:
            queues[kind] = [j for j in queues[kind] if args.only in j[0]]
        if queues["copy"]:
            subprocess.run(["cp", "-a", guest, TEMP / "copy"], check=True)
            shutil.copy2(TEMP / "big.bin", TEMP / "copy/big.bin")
        print(f"temporary files: {used(TEMP)} MiB", flush=True)
        for k, j in queues.items():
            threads.append(threading.Thread(target=queue, args=(k, j, guest, evidence, errors), daemon=True))
            threads[-1].start()
        while any(t.is_alive() for t in threads):
            time.sleep(0.2)
    finally:
        for s in (signal.SIGINT, signal.SIGTERM, signal.SIGHUP):    # let the removal finish
            signal.signal(s, signal.SIG_IGN)
        stop.set()
        with lock:
            for process in live:
                if process.poll() is None:
                    kill(process)
        for t in threads:               # nothing may write while the files go
            t.join(30)
        size = used(TEMP) if TEMP.exists() else 0
        remove()
        print(f"removed {TEMP}: {size} MiB; exists={TEMP.exists()}", flush=True)
    for error in errors:
        print("ERROR", error)
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())

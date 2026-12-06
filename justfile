run:
    bazel run //lettergrams:solver

debug:
    bazel run --run_under="gdb" -c dbg //lettergrams:solver
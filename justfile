run:
    bazel run //lettergrams:solver

debug:
    bazel run --run_under="gdb" -c dbg //lettergrams:solver

profile:
    bazel run --run_under="perf record -g -o $PWD/perf.data" --copt=-O2 --copt=-g --copt=-fno-omit-frame-pointer //lettergrams:solver

time:
    bazel run --run_under="time" //lettergrams:solver


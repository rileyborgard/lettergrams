
load("@rules_cc//cc:cc_binary.bzl", "cc_binary")
load("@rules_cc//cc:cc_library.bzl", "cc_library")

cc_library(
    name = "constants",
    hdrs = ["constants.h"],
)

cc_library(
    name = "tile",
    hdrs = ["tile.h"],
    srcs = ["tile.cc"],
)

cc_library(
    name = "level",
    hdrs = ["level.h"],
    srcs = ["level.cc"],
    deps = [
        ":tile",
        ":constants"
    ],
)

cc_library(
    name = "letter_tracker",
    hdrs = ["letter_tracker.h"],
)

cc_library(
    name = "grid",
    hdrs = ["grid.h"],
)

cc_library(
    name = "solution",
    hdrs = ["solution.h"],
    srcs = ["solution.cc"],
    deps = [
        ":constants",
        ":grid",
    ],
)

cc_library(
    name = "dictionary",
    hdrs = ["dictionary.h"],
    srcs = ["dictionary.cc"],
    deps = [
        ":letter_tracker",
        ":level",
    ],
)

cc_library(
    name = "solution_builder",
    hdrs = ["solution_builder.h"],
    deps = [
        ":constants",
        ":dictionary",
        ":solution",
        ":level",
    ],
)

cc_binary(
    name = "solver",
    srcs = ["solver.cc"],
    data = [
        "res/dictionary.txt",
        "res/level.txt",
        "res/points.txt",
    ],
    deps = [
        ":dictionary",
        ":level",
        ":letter_tracker",
        ":solution",
        ":solution_builder",
        ":tile",
    ],
)


load("@rules_cc//cc:cc_binary.bzl", "cc_binary")
load("@rules_cc//cc:cc_library.bzl", "cc_library")

cc_library(
    name = "constants",
    hdrs = ["constants.h"],
)

cc_library(
    name = "tile",
    hdrs = ["tile.h"],
)

cc_library(
    name = "level",
    hdrs = ["level.h"],
    deps = [
        ":tile",
        ":constants"
    ],
)

cc_binary(
    name = "lettergrams",
    srcs = ["lettergrams.cc"],
    data = [
        "res/dictionary.txt",
        "res/level.txt",
        "res/points.txt",
    ],
    deps = [
        ":level",
        ":tile",
    ],
)

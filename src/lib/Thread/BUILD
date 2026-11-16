load("@rules_cc//cc:defs.bzl", "cc_library")

cc_library (
    name = "Thread",
    deps = [
        "_Thread",
        "Queue"
    ],
    visibility = ["//visibility:public"]
)

cc_library (
    name = "_Thread",
    srcs = ["Thread.cc"],
    hdrs = ["Thread.h"],
    copts = [
        "-Isrc/lib",
        "--std=c++23",
        "-Iexternal/boost.filesystem+/include",
    ],
    visibility = ["//visibility:public"],
    deps = [
        "@boost.filesystem",
        "//src/lib/Match:Engine",
        "//src/lib/Thread:Queue",
        "//src/lib/Misc:Util",
    ]
)

cc_library (
    name = "Queue",
    srcs = ["Queue.cc"],
    hdrs = ["Queue.h"],
    copts = [
        "-Isrc/lib",
        "--std=c++23",
    ],
    visibility = ["//visibility:public"]
)

load("@rules_cc//cc:defs.bzl", "cc_test")

cc_test(
    name = "ThreadTest",
    srcs = ["ThreadTest.cc"],
    copts = [
        "-Isrc/lib",
        "--std=c++23",
        "-Iexternal/boost.filesystem+/include",
    ],
    deps = [
        "@googletest//:gtest",
        "@googletest//:gtest_main",
        "@boost.filesystem",
        "//src/lib/Thread:Thread",
    ]
)

cc_test(
    name = "QueueTest",
    srcs = ["QueueTest.cc"],
    copts = [
        "-Isrc/lib",
        "--std=c++23",
    ],
    deps = [
        "@googletest//:gtest",
        "@googletest//:gtest_main",
        "//src/lib/Thread:Queue",
    ]
)

cc_test(
    name = "re2Test",
    srcs = ["re2Test.cc"],
    copts = [
        "-Isrc/lib",
        "--std=c++23",
        "-Iexternal/re2+",
    ],
    deps = [
        "@googletest//:gtest",
        "@googletest//:gtest_main",
        "@re2",
    ]
)

cc_test(
    name = "FormatTest",
    srcs = ["FormatTest.cc"],
    copts = [
        "-Isrc/lib",
        "--std=c++23",
    ],
    deps = [
        "@googletest//:gtest",
        "@googletest//:gtest_main",
        "//src/lib/Output:Format"
    ]
)

cc_test(
    name = "FileTest",
    srcs = ["FileTest.cc"],
    copts = [
        "-Isrc/lib",
        "-Iexternal/boost.filesystem+/include",
        "--std=c++23",
    ],
    deps = [
        "@googletest//:gtest",
        "@googletest//:gtest_main",
        "//src/lib/File:File",
        "@boost.filesystem"
    ]
)

cc_test(
    name = "RegexTest",
    srcs = ["RegexTest.cc"],
    copts = [
        "-Isrc/lib",
        "-Iexternal/boost.filesystem+/include",
        "--std=c++23",
    ],
    data = ["A_Pale_View_of_Hills.txt"],
    deps = [
        "@googletest//:gtest",
        "@googletest//:gtest_main",
        "//src/lib/Match:Match",
        "@boost.filesystem"
    ]
)

cc_test(
    name = "BoyerMooreTest",
    srcs = ["BoyerMooreTest.cc"],
    copts = [
        "-Isrc/lib",
        "--std=c++23",
        "-Iexternal/boost.filesystem+/include",
    ],
    data = ["A_Pale_View_of_Hills.txt"],
    deps = [
        "@googletest//:gtest",
        "@googletest//:gtest_main",
        "//src/lib/Match:Match",
        "//src/lib/File:File",
        "@boost.filesystem"
    ]
)

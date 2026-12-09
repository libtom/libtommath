// swift-tools-version:5.0
// The swift-tools-version declares the minimum version of Swift required to build this package.

import PackageDescription

let package = Package(
    name: "tommath",
    platforms: [
        .macOS("10.10"), .iOS("9.0"), .tvOS("9.0")
    ],
    products: [
        // Products define the executables and libraries a package produces, and make them visible to other packages.
        .library(
            name: "libtommath",
            targets: ["libtommath"])
    ],
    dependencies: [
        // Dependencies declare other packages that this package depends on.
        // .package(url: /* package url */, from: "1.0.0"),
    ],
    targets: [
        // Targets are the basic building blocks of a package. A target can define a module or a test suite.
        // Targets can depend on other targets in this package, and on products in packages this package depends on.
        .target(
            name: "libtommath",
            path: ".",
            exclude: [
				"demo", "doc", "etc", "logs", "mtest", "modulemap", // directories
				"README.md", "CMakeLists.txt", "LICENSE", "appveyor.yml",
				"astylerc", "bn.pdf", "changes.txt", "helper.pl", "libtommath.pc.in",
				"libtommath_VS2008.sln", "libtommath_VS2008.vcproj", "makefile",
				"makefile.mingw", "makefile.msvc", "makefile.shared", "makefile.unix",
				"makefile_include.mk", "testme.sh", "sources.cmake"
			],
            sources: ["."],
            publicHeadersPath: "modulemap",
            cSettings: [
//                .unsafeFlags(["-flto=thin"])  // for Dead Code Elimination
            ]),
        .testTarget(name: "TommathTests",
                    dependencies: ["libtommath"],
                    path: "demo",
                    sources: ["tommath_tests.swift"])
    ],
    cLanguageStandard: .gnu11,
    cxxLanguageStandard: .gnucxx14
)

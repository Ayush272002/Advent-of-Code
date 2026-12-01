from conan import ConanFile
from conan.tools.build import check_min_cppstd
from conan.tools.cmake import CMakeDeps, CMakeToolchain, cmake_layout


class AdventOfCodeConan(ConanFile):
    name = "aoc"
    description = "Advent of Code solutions in C++."
    settings = "os", "compiler", "build_type", "arch"

    def generate(self):
        CMakeDeps(self).generate()
        tc = CMakeToolchain(self)
        tc.user_presets_path = False
        tc.generate()

    def requirements(self):
        self.requires("libcurl/8.17.0")
        self.requires("cli11/2.5.0")

    def validate(self):
        check_min_cppstd(self, 23)

    def layout(self):
        cmake_layout(self)

# MIT LICENSE - Copyright (c) Ralph Desir 2026
#
# Build
#
# This script implements the task definition for the build task. The build task automates the compiling and
# linking steps to create a binary.
#
# What is write_platform.rb?
#
# The script write_platform.rb implements a simple ruby method named write_platform to generate a header file
# for the PlatformNDK called Platform.h. This header is generated at build time and shows the platform that the
# build was built on. A number of expected platforms are tested against in Tests/General/Kernel.rb, within the
# constant_platform_values? block, you can add your platform there if it isn't already.

require_relative 'write_platform.rb'

module GameAutomation
  module Build
    def self.executable(compiler, spec, executable)
      cflags  = %W(#{spec.optimizations} #{spec.warnings} #{spec.includes} #{spec.defines}).join(' ')
      objects = spec.sources.ext('.o')

      compile(compiler, cflags, spec.pkgs)

      link_executable(compiler, cflags, objects, executable, spec.pkgs)

      write_platform
    end

    def self.pkg_config(opt, pkgs)
      `pkg-config --#{opt} #{pkgs}`
    end

    def self.compile(compiler, cflags, pkgs)
      rule '.o' => '.c' do |file_task|
        src      = file_task.source
        obj      = "#{File.basename src, '.c'}.o"
        dirname  = src.split('/').first
        path_obj = "#{dirname}/#{obj}"

        # Compile individual object files.
        sh "#{compiler} #{cflags} -c #{src} -o #{path_obj} #{ pkg_config('cflags', pkgs) }"
      end
    end

    def self.link_executable(compiler, cflags, objects, executable, pkgs)
      desc 'Builds all source files'
      task :build => objects do
        # Link object files into the binary executable.
        sh "#{compiler} #{cflags} #{objects} -o #{executable} #{ pkg_config('libs', pkgs) }"
      end
    end
  end
end

def build(the_executable: nil, with_the_compiler: nil)
  spec = Struct.new(:CompilerCSpec,
                    :optimizations,
                    :warnings,
                    :includes,
                    :defines,
                    :sources,
                    :pkgs).new

  # Set Specifications
  yield(spec)

  # Build based on specifications.
  Build.executable(with_the_compiler, spec, the_executable)
end

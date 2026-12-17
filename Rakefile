# Task Automation Definitions
#
# This file uses both the rake DSL and a custom DSL for defining rake tasks. This makes it easier to read, understand,
# and edit the automation task needed for this project.
#
# Rake
#
# General Documentation:    https://ruby.github.io/rake/
# Domain-Specific Language: https://ruby.github.io/rake/Rake/DSL.html

require          'rake/clean'
require_relative 'Tasks/tasks.rb'

# Command Names
# NOTE: Some documents may, make a specific reference to a given EXECUTABLE or COMPILER_MRB name.
# Make sure you update the documents if you change the names of these constants.

EXECUTABLE   = ENV['BIN'] || 'platform'
COMPILER_C   = ENV['CC']  || 'cc'
COMPILER_MRB = "#{EXECUTABLE}-mrbc"

# Paths

DIRNAME_SOURCE    = 'Src'
DIRNAME_INCLUDE   = 'Include'
DIRNAME_NATIVE    = 'Native'
DIRNAME_MRBLIB    = 'Mrblib'
PATH_NATIVE       = "#{DIRNAME_INCLUDE}/#{DIRNAME_NATIVE}"
PREFIX            = ENV['PREFIX'] || "#{ENV['HOME']}/.local"
PREFIX_EXECUTABLE = "#{PREFIX}/bin"
PREFIX_INCLUDE    = "#{PREFIX}/include/PlatformNDK"

# Flags

FLAGS_OPTIMIZATION = %w(-O2).join(' ')
FLAGS_WARNING      = %w(-Wall -Werror -Wextra).join(' ')
FLAGS_INCLUDE      = %W(-I #{DIRNAME_INCLUDE}).join(' ')
LEVEL_ASSERT       = ENV['ASSERT_LEVEL'] || '2'
FLAGS_DEFINE       = %W(-D _GNU_SOURCE -D SDL_ASSERT_LEVEL=#{LEVEL_ASSERT}).join(' ')
PKGS               = %w(platform-mruby sdl3 physfs sdl3-mixer).join(' ')
SOURCES            = FileList["#{DIRNAME_SOURCE}/*.c"]

# Task Definitions

# Aliases for the file utility methods.
# These can be used by any of the task blocks below.

alias :copy_dir   :cp_r
alias :change_dir :cd

build :the_executable => EXECUTABLE, :with_the_compiler => COMPILER_C do |compiler|
  compiler.optimizations = FLAGS_OPTIMIZATION
  compiler.warnings      = FLAGS_WARNING
  compiler.includes      = FLAGS_INCLUDE
  compiler.defines       = FLAGS_DEFINE
  compiler.sources       = SOURCES
  compiler.pkgs          = PKGS
end

compile :bytecode_array, :to => DIRNAME_MRBLIB, :with_the_compiler => COMPILER_MRB do
  verbose = !task.application.options.silent

  # This assumes the established workflow, where only one script is compiled at a time.
  move Dir["#{DIRNAME_MRBLIB}/*.c"].first, DIRNAME_INCLUDE, :verbose => verbose
end

compile :bytecode_file, :to => DIRNAME_MRBLIB, :with_the_compiler => COMPILER_MRB

installer :install, EXECUTABLE, :to => PREFIX_EXECUTABLE do |task|
  verbose = !task.application.options.silent

  copy_dir PATH_NATIVE, PREFIX_INCLUDE, verbose: verbose
end

installer :uninstall, EXECUTABLE, :to => PREFIX_EXECUTABLE do |task|
  verbose = !task.application.options.silent

  change_dir(PREFIX_INCLUDE, verbose: verbose) { rm_rf(DIRNAME_NATIVE, verbose: verbose) }
end

test :using => "../../#{EXECUTABLE}", :compile_using => {c_compiler: COMPILER_C, :with_these_pkgs => PKGS} do |path|
  path.general      = 'Tests/General'
  path.graphics     = 'Tests/Graphics'
  path.audio        = 'Tests/Audio'
  path.inputs       = 'Tests/Inputs'
  path.environments = 'Tests/Environments'
end

generate_file

CLEAN.include("#{DIRNAME_SOURCE}/*.o", EXECUTABLE)

# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Test the API of the General subsystem.

# Constants

PATH_KERNEL_SCRIPT = 'General/Kernel.rb'.freeze

# Constants Tests

def constants_defined?
  constants = %w(
                  EXECUTABLE_NAME
                  ARGV
                  MAJOR
                  MINOR
                  PATCH
                  RELEASE_TYPE
                  COPYRIGHT
                  PLATFORM
                  NATIVE_LOAD_COUNT_MAX
                )

  constants.constants_defined? :within => Kernel
end

def constants_kinds?
  EXECUTABLE_NAME.string?    &&
  ARGV.array?                &&
  MAJOR.string?              &&
  MINOR.string?              &&
  PATCH.string?              &&
  RELEASE_TYPE.string?       &&
  COPYRIGHT.string?          &&
  PLATFORM.string?           &&
  NATIVE_LOAD_COUNT_MAX.int?
end

def constants_values?
  EXECUTABLE_NAME.eql?('../../platform')                         &&
  ARGV.join(' ').eql?('-foo -bar')                               &&
  MAJOR.eql?('0')                                                &&
  MINOR.eql?('1')                                                &&
  PATCH.eql?('0')                                                &&
  RELEASE_TYPE.eql?('')                                          &&
  COPYRIGHT.eql?('MIT LICENSE - Copyright (c) 2026 Ralph Desir') &&
  NATIVE_LOAD_COUNT_MAX.eql?(50)
end

def constants_platform_values?
  PLATFORM.eql?('x86_64-linux')     ||
  PLATFORM.eql?('aarch64-linux')    ||
  PLATFORM.eql?('armv7l-linux')     ||
  PLATFORM.eql?('armv6l-linux')     ||
  PLATFORM.eql?('i686-linux')       ||
  PLATFORM.eql?('i386-linux')       ||
  PLATFORM.eql?('riscv64-linux')    ||
  PLATFORM.eql?('ppc64le-linux')    ||
  PLATFORM.eql?('ppc64-linux')      ||
  PLATFORM.eql?('s390x-linux')      ||
  PLATFORM.eql?('mips-linux')       ||
  PLATFORM.eql?('mips64-linux')     ||
  PLATFORM.eql?('x86_64-darwin')    ||
  PLATFORM.eql?('arm64-darwin')     ||
  PLATFORM.eql?('x86_64-netbsd')    ||
  PLATFORM.eql?('amd64-netbsd')     ||
  PLATFORM.eql?('i386-netbsd')      ||
  PLATFORM.eql?('aarch64-netbsd')   ||
  PLATFORM.eql?('armv7-netbsd')     ||
  PLATFORM.eql?('powerpc-netbsd')   ||
  PLATFORM.eql?('sparc64-netbsd')   ||
  PLATFORM.eql?('x86_64-msys_nt')   ||
  PLATFORM.eql?('x86_64-cygwin_nt')
end

send_test :found_at => PATH_KERNEL_SCRIPT, :within_block => :constants? do

  failure? constants_defined?

  format = 'A Constant is the wrong %s'

  failure? constants_kinds?,           :message => formatted_message(format, 'kind')
  failure? constants_values?,          :message => formatted_message(format, 'value')
  failure? constants_platform_values?, :message => formatted_message(format, 'value')

  PASSING
end

# Methods Tests

def methods_defined?
  %w(assert_true absolute_path open_url).methods_defined? :within => Kernel
end

def method_kinds?(status_nil)
  absolute_path('.').string? &&
  status_nil                 &&
  clear_error.nil?
end

def method_values?(status_nil)
  absolute_path = ENV['PWD'] + '/' + 'Tests/General'

  # The absolute_path test could fail if not called from the parent directory.
  absolute_path('.').eql?(absolute_path) &&
  status_nil                             &&
  clear_error.nil?
end

send_test :found_at => PATH_KERNEL_SCRIPT, :within_block => :methods? do

  failure? methods_defined?

  status_nil = open_url('.').nil?

  format = 'A Method is the wrong %s'

  failure? method_kinds?(status_nil),  :message => formatted_message(format, 'kind')
  failure? method_values?(status_nil), :message => formatted_message(format, 'value')

  PASSING
end

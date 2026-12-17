# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Test the API of the General subsystem.

# Constants

PATH_ARRAY_SCRIPT = 'General/Array.rb'.freeze

# Instance Methods Tests

def instance_methods_defined?
  %w(limit update).methods_defined? :within => []
end

def instance_methods_limit_kinds?
  [].limit.int?
end

def instance_methods_limit_values?
  array = [1, 2, 3]

  limit = array.limit
  size  = array.size

  limit.eql?(size - 1)
end

def instance_methods_update_kinds?
  [[], []].update.array?
end

def instance_methods_update_values?
  array  = [[], []]
  status = nil

  array.update.each { |a| break unless status = a.array? }

  status
end

send_test :found_at => PATH_ARRAY_SCRIPT, :within_block => :instance_methods? do
  failure? instance_methods_defined?

  format = 'An Instance Method is the wrong %s'

  failure? instance_methods_limit_kinds?,  :message => formatted_message(format, 'kind')
  failure? instance_methods_limit_values?, :message => formatted_message(format, 'value')

  failure? instance_methods_update_kinds?,  :message => formatted_message(format, 'kind')
  failure? instance_methods_update_values?, :message => formatted_message(format, 'value')

  PASSING
end

# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Test the API of the General subsystem.

# Constants

PATH_INTEGER_SCRIPT = 'General/Integer.rb'.freeze

# Instance Methods Tests

def instance_methods_defined?
  methods = %w(backward forward)

  methods.methods_defined? :within => 777
end

def instance_methods_backward_kinds?
  0.backward(4).int?
end

def instance_methods_backward_values?
  4.backward(4).eql?(3) &&
  3.backward(4).eql?(2) &&
  2.backward(4).eql?(1) &&
  1.backward(4).eql?(0) &&
  0.backward(4).eql?(4)
end

def instance_methods_forward_kind?
  4.forward(4).int?
end

def instance_methods_forward_values?
  0.forward(4).eql?(1) &&
  1.forward(4).eql?(2) &&
  2.forward(4).eql?(3) &&
  3.forward(4).eql?(4) &&
  4.forward(4).eql?(0)
end

send_test :found_at => PATH_INTEGER_SCRIPT, :within_block => :instance_methods? do
  failure? instance_methods_defined?

  format = 'An Instance Method is the wrong %s'

  failure? instance_methods_backward_kinds?,  :message => formatted_message(format, 'kind')
  failure? instance_methods_backward_values?, :message => formatted_message(format, 'value')

  failure? instance_methods_forward_kind?,   :message => formatted_message(format, 'kind')
  failure? instance_methods_forward_values?, :message => formatted_message(format, 'value')

  PASSING
end

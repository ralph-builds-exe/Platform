# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Entry Point

# Initial Loading Tests

def symbol_not_defined(symbol)
  "#{symbol} Is Not Defined"
end

[:load_mrb, :load_native_basic].each do |symbol|
  value_a = Kernel.respond_to?(symbol)
  value_b = true

  assert_true(symbol_not_defined(symbol), value_a, value_b)
end

symbol  = :load_native
value_a = Object.respond_to?(symbol)
value_b = true

assert_true(symbol_not_defined(symbol), value_a, value_b)

# Testing Framework and Tests

load_mrb '../../Test.rb'
load_mrb 'Kernel.rb'
load_mrb 'Integer.rb'
load_mrb 'Array.rb'
load_mrb 'Math.rb'
load_mrb 'Time.rb'
load_mrb 'Power.rb'
load_mrb 'Process.rb'
load_mrb 'Timer.rb'

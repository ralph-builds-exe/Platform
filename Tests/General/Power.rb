# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Test the API of the General subsystem.

# Constants

PATH_POWER_SCRIPT = 'General/Power.rb'.freeze

# Methods Tests

def methods_defined?
  methods = %w(
                unknown?
                on_battery?
                no_battery?
                charging?
                charged?
                seconds
                percentage
              )

  methods.methods_defined? :within => Power
end

def methods_kinds?
  Power.unknown?.bool?    &&
  Power.on_battery?.bool? &&
  Power.no_battery?.bool? &&
  Power.charging?.bool?   &&
  Power.charged?.bool?    &&
  Power.seconds.int?      &&
  Power.percentage.int?
end

def methods_values?
  unknown        = Power.unknown?
  on_battery     = Power.on_battery?
  no_battery     = Power.no_battery?
  charging       = Power.charging?
  charged        = Power.charged?
  seconds        = Power.seconds
  percent        = Power.percentage
  status_battery = false
  status_amount  = false

  status_battery = (unknown.eql?(true)    || unknown.eql?(false))    &&
                   (on_battery.eql?(true) || on_battery.eql?(false)) &&
                   (no_battery.eql?(true) || no_battery.eql?(false)) &&
                   (charging.eql?(true)   || charging.eql?(false))   &&
                   (charged.eql?(true)    || charged.eql?(false))

  if no_battery || unknown
    status_amount = (seconds.eql?(-1) || percent.eql?(-1))
  else
    status_amount = (seconds.greater_than?(0) || percent.greater_than?(0))
  end

  status_battery && status_amount
end

send_test :found_at => PATH_POWER_SCRIPT, :within_block => :methods do
  failure? methods_defined?

  format = 'A Method is the wrong %s'

  failure? methods_kinds?,  :message => formatted_message(format, 'kind')
  failure? methods_values?, :message => formatted_message(format, 'value')

  PASSING
end

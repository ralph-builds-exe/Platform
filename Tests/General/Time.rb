# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Test the API of the General subsystem.

# Constants

PATH_TIME_SCRIPT = 'General/Time.rb'.freeze

# Constants Tests

def constants_defined?
  constants = %w(
                  MAX
                  MIN
                  DATE_FORMAT_YYYYMMDD
                  DATE_FORMAT_DDMMYYYY
                  DATE_FORMAT_MMDDYYYY
                  FORMAT_24HR
                  FORMAT_12HR
                )

  constants.constants_defined? :within => Time
end

def constants_kinds?
  Time::MAX.int?                  &&
  Time::MIN.int?                  &&
  Time::DATE_FORMAT_YYYYMMDD.int? &&
  Time::DATE_FORMAT_DDMMYYYY.int? &&
  Time::DATE_FORMAT_MMDDYYYY.int? &&
  Time::FORMAT_24HR.int?          &&
  Time::FORMAT_12HR.int?
end

def constants_values?
  Time::MAX.eql?(Math::INT_MAX)      &&
  Time::MIN.eql?(Math::INT_MIN)      &&
  Time::DATE_FORMAT_YYYYMMDD.eql?(0) &&
  Time::DATE_FORMAT_DDMMYYYY.eql?(1) &&
  Time::DATE_FORMAT_MMDDYYYY.eql?(2) &&
  Time::FORMAT_24HR.eql?(0)          &&
  Time::FORMAT_12HR.eql?(1)
end

send_test :found_at => PATH_TIME_SCRIPT, :within_block => :constants? do
  failure? constants_defined?

  format = 'A Constant is the wrong %s'

  failure? constants_kinds?,  :message => formatted_message(format, 'kind')
  failure? constants_values?, :message => formatted_message(format, 'value')

  PASSING
end

def methods_defined?
  methods = %w(
                now
                format_date
                format
                to_seconds
                to_nanoseconds
              )

  methods.methods_defined? :within => Time
end

# Methods Tests

def kinds_fileutils_stat?
  filename = 'Time.rb'

  FileUtils::Stat.create_time(filename).int? &&
  FileUtils::Stat.modify_time(filename).int? &&
  FileUtils::Stat.access_time(filename).int?
end

def kinds_now?
  access_time       = FileUtils::Stat.access_time('Time.rb')
  time_now          = Time.now
  time_access_local = Time.now(access_time)
  time_access_utc   = Time.now(access_time, false)

  time_now.hash?          &&
  time_access_local.hash? &&
  time_access_utc.hash?
end

def methods_kinds?
  kinds_fileutils_stat?          &&
  kinds_now?                     &&
  Time.format_date.int?          &&
  Time.format.int?               &&
  Time.to_seconds(1000).int?     &&
  Time.to_nanoseconds(1000).int?
end

def valid_time?(time)
  # Ranges taken from: https://wiki.libsdl.org/SDL3/SDL_DateTime
  years       = 1969..2030
  months      = 1..31
  hours       = 0..23
  days        = 0..31
  minutes     = 0..59
  seconds     = 0..60
  nanoseconds = 0..999999999

  if time.hash?
    years.include?(time[:year])             &&
    months.include?(time[:month])           &&
    hours.include?(time[:hour])             &&
    days.include?(time[:day])               &&
    seconds.include?(time[:second])         &&
    nanoseconds.include?(time[:nanosecond])
  else
    false
  end
end

def valid_utc?(time)
  utc_offset = time[:utc_offset]

  if time.hash?
    (-12 * 3600..14 * 3600).include?(utc_offset)
  else
    false
  end
end

def method_fileutils_stat_values?
  filename    = 'Time.rb'
  create_time = FileUtils::Stat.create_time(filename)
  modify_time = FileUtils::Stat.modify_time(filename)
  access_time = FileUtils::Stat.access_time(filename)

  valid_time?(Time.now(create_time)) &&
  valid_time?(Time.now(modify_time)) &&
  valid_time?(Time.now(access_time))
end

def method_now_values?
  access_time       = FileUtils::Stat.access_time('Time.rb')
  time_now          = Time.now
  time_access_local = Time.now(access_time)
  time_access_utc   = Time.now(access_time, false)

  valid_time?(time_now)          &&
  valid_time?(time_access_local) &&
  valid_utc?(time_access_utc) 
end

def method_format_date_values?
  date_format = Time.format_date

  date_format.eql?(Time::DATE_FORMAT_YYYYMMDD) ||
  date_format.eql?(Time::DATE_FORMAT_DDMMYYYY) ||
  date_format.eql?(Time::DATE_FORMAT_MMDDYYYY)
end

def method_format_values?
  format = Time.format

  format.eql?(Time::FORMAT_24HR) ||
  format.eql?(Time::FORMAT_12HR)
end

def method_to_seconds_values?
  Time.to_seconds(2000000000).eql?(2)
end

def method_to_nanoseconds_values?
  Time.to_nanoseconds(2).eql?(2000000000)
end

def methods_values?
  method_fileutils_stat_values? &&
  method_now_values?            &&
  method_format_date_values?    &&
  method_format_values?         &&
  method_to_seconds_values?     &&
  method_to_nanoseconds_values?
end

send_test :found_at => PATH_TIME_SCRIPT, :within_block => :methods? do
  failure? methods_defined?

  format = 'A Method is the wrong %s'

  failure? methods_kinds?,  :message => formatted_message(format, 'kind')
  failure? methods_values?, :message => formatted_message(format, 'value')

  PASSING
end

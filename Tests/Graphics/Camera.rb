# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Tests for the Camera object's device related functionality. Rendering is tested in Graphics.rb.

# Constants

PATH_CAMERA_SCRIPT = 'Graphics/Camera.rb'.freeze

# Constants Tests

def constants_defined?
  %w(
      PERMISSION_DENIED
      PERMISSION_PENDING
      PERMISSION_APPROVED
      POSITION_UNKNOWN
      POSITION_FRONT
      POSITION_BACK
    ).constants_defined? :within => Camera
end

def constants_kinds?
  Camera::PERMISSION_DENIED.int?   &&
  Camera::PERMISSION_PENDING.int?  &&
  Camera::PERMISSION_APPROVED.int? &&
  Camera::POSITION_UNKNOWN.int?    &&
  Camera::POSITION_FRONT.int?      &&
  Camera::POSITION_BACK.int?
end

send_test :found_at => PATH_CAMERA_SCRIPT, :within_block => :constants? do
  failure? constants_defined?

  failure? constants_kinds?, :message => 'A Camera Constant is the wrong kind!'

  PASSING
end

# Class Methods Tests

def class_methods_defined?
  %w(ids name open).methods_defined? :within => Camera
end

def class_methods_ids?
  status = PASSING
  ids    = Camera.ids

  if ids.array?
    ids.each { |i| break unless status = i.int? }
  else
    status = FAILURE
  end

  status
end

def class_methods_name?
  status = PASSING

  Camera.ids.each do |i|
    name   = Camera.name(i)
    status = name.string? && !name.empty?
  end

  status
end

def class_methods_open?(which)
  camera = Camera.open(which)

  begin
    status_kind = camera.is_a?(Camera)
  ensure
    camera.close
  end

  status_kind && camera.closed?
end

def class_methods_open_with_block?(which)
  Camera.open(which) { |camera| camera.is_a?(Camera) }
end

send_test :found_at => PATH_CAMERA_SCRIPT, :within_block => :class_methods? do
  failure? class_methods_defined?

  failure? class_methods_ids?,  :message => 'Camera IDs testing failed!'
  failure? class_methods_name?, :message => 'A Camera name is invalid!'
  Camera.ids.each do |which|
    failure? class_methods_open?(which),            :message => 'Camera failed to be opened!'
    failure? class_methods_open_with_block?(which), :message => 'Camera failed to be opened with block!'
  end

  PASSING
end

# Instance Methods Tests

def instance_methods_defined?(camera)
  %w(
      close
      closed?
      permission
      position
      name
      save
      update
    ).methods_defined? :within => camera
end

def instance_methods_kinds?(camera)
  camera.permission.int? &&
  camera.position.int?   &&
  camera.name.string?
end

def instance_methods_clone?(camera)
  recover? { camera.clone }
end

def instance_methods_permission?(camera)
  camera.permission.eql?(Camera::PERMISSION_DENIED)   ||
  camera.permission.eql?(Camera::PERMISSION_PENDING)  ||
  camera.permission.eql?(Camera::PERMISSION_APPROVED)
end

def instance_methods_position?(camera)
  camera.position.eql?(Camera::POSITION_UNKNOWN) ||
  camera.position.eql?(Camera::POSITION_FRONT)   ||
  camera.position.eql?(Camera::POSITION_BACK)
end

def instance_methods_name?(camera, which)
  camera.name.eql?(Camera.name(which))
end

send_test :found_at => PATH_CAMERA_SCRIPT, :within_block => :instance_methods? do
  Camera.ids.each do |which|
    camera = Camera.open(which)

    begin
      failure? instance_methods_defined?(camera)

      format_kind  = 'An Instance Method is the wrong %s!'
      format_value = 'The Instance Method %s is the wrong!'

      failure? instance_methods_kinds?(camera),       :message => formatted_message(format_kind, 'kind')
      failure? instance_methods_clone?(camera),       :message => 'The Camera object is expected to fail if cloned!'
      failure? instance_methods_permission?(camera),  :message => formatted_message(format_value, 'permission')
      failure? instance_methods_position?(camera),    :message => formatted_message(format_value, 'position')
      failure? instance_methods_name?(camera, which), :message => formatted_message(format_value, 'name')
    ensure
      camera.close
    end
  end

  PASSING
end

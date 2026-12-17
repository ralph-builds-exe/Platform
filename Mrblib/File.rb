# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Represent A File On A Filesystem

class ::File
  def self.open(path, mode)
    file = self.new(path, mode)

    if block_given?

      begin
        obj = yield(file)
      ensure
        file.close
      end

      return obj
    end

    file
  end
end

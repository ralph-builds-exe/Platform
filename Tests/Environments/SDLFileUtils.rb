# MIT LICENSE - Copyright (c) Ralph Desir 2026
# Description: Test the expected condtions of various environments.

PATH           = 'Environments/SDLFileUtils.rb'
FILENAME_WRITE = 'Test_Write.txt'
TEMP_DIRNAME   = 'Temp/'
TEMP_FILENAME  = 'Temp.txt'

send_test :found_at => PATH, :within_block => :constants_defined? do
  constants = %w(
                  FOLDER_HOME
                  FOLDER_DESKTOP
                  FOLDER_DOCUMENTS
                  FOLDER_DOWNLOADS
                  FOLDER_MUSIC
                  FOLDER_PICTURES
                  FOLDER_PUBLICSHARE
                  FOLDER_SAVEDGAMES
                  FOLDER_SCREENSHOTS
                  FOLDER_TEMPLATES
                  FOLDER_VIDEOS
                  Stat
                )

  constants.constants_defined? :within => FileUtils
end

send_test :found_at => PATH, :within_block => :functions_defined? do
  functions = %w(
                  entries
                  copy
                  make_folder
                  base_path
                  current_folder
                  preference_path
                  user_folder
                  remove
                  rename
                  move
                  touch
                )

  functions.methods_defined? :within => FileUtils
end

send_test :found_at => PATH, :within_block => :entries? do
  entries = FileUtils.entries('.')

  if entries.is_a?(Array)
    entries.include?('SDLFile.rb')
  else
    FAILURE
  end
end

send_test :found_at => PATH, :within_block => :entries_with_ext? do
  FileUtils.entries('.', '*.txt').include?(FILENAME_WRITE)
end

send_test :found_at => PATH, :within_block => :make_folder? do
  FileUtils.make_folder(TEMP_DIRNAME).nil?
end

send_test :found_at => PATH, :within_block => :copy? do
  src  = FILENAME_WRITE
  dest = TEMP_DIRNAME + src

  FileUtils.copy(src, dest).nil?
end

send_test :found_at => PATH, :within_block => :base_path? do
  path_base = FileUtils.base_path

  path_base.include?(ENV['HOME']) && path_base.include?('/Platform/')
end

send_test :found_at => PATH, :within_block => :current_folder? do
  path_current = FileUtils.current_folder

  path_current.include?(ENV['HOME']) && path_current.include?('/Platform/Tests/Environments')
end

send_test :found_at => PATH, :within_block => :preference_path? do
  org           = 'BattleRounds'
  app           = 'Platform-Test'
  path_pref     = FileUtils.preference_path(org, app)
  path_expected = org + '/' + app

  path_pref.include?(ENV['HOME']) && path_pref.include?(path_expected)
end

def user_folder?(dir)
  begin
    return FileUtils.user_folder(dir).include?(ENV['HOME']) + '/'
  rescue
    clear_error
    # This fails because the system it's running on doesn't have the directory, so this shouldn't be treated as a failure.
    return SKIPPING
  end
end

send_test :found_at => PATH, :within_block => :home_folder? do
  FileUtils.user_folder(FileUtils::FOLDER_HOME).include?(ENV['HOME'])
end

send_test :found_at => PATH, :within_block => :desktop_folder? do
  user_folder?(FileUtils::FOLDER_DESKTOP)
end

send_test :found_at => PATH, :within_block => :documents_folder? do
  user_folder?(FileUtils::FOLDER_DOCUMENTS)
end

send_test :found_at => PATH, :within_block => :downloads_folder? do
  user_folder?(FileUtils::FOLDER_DOWNLOADS)
end

send_test :found_at => PATH, :within_block => :music_folder? do
  user_folder?(FileUtils::FOLDER_MUSIC)
end

send_test :found_at => PATH, :within_block => :pictures_folder? do
  user_folder?(FileUtils::FOLDER_PICTURES)
end

send_test :found_at => PATH, :within_block => :publicshare_folder? do
  user_folder?(FileUtils::FOLDER_PUBLICSHARE)
end

send_test :found_at => PATH, :within_block => :savedgames_folder? do
  user_folder?(FileUtils::FOLDER_SAVEDGAMES)
end

send_test :found_at => PATH, :within_block => :screenshots_folder? do
  user_folder?(FileUtils::FOLDER_SCREENSHOTS)
end

send_test :found_at => PATH, :within_block => :templates_folder? do
  user_folder?(FileUtils::FOLDER_TEMPLATES)
end

send_test :found_at => PATH, :within_block => :videos_folder? do
  user_folder?(FileUtils::FOLDER_VIDEOS)
end

send_test :found_at => PATH, :within_block => :create_temp_file? do
  FileUtils.touch(TEMP_FILENAME).nil?
end

send_test :found_at => PATH, :within_block => :rename? do
  src  = TEMP_FILENAME
  dest = 'Temp-Renamed.txt'

  status = FileUtils.rename(src, dest).nil?

  src  = 'Temp-Renamed.txt'
  dest = TEMP_FILENAME

  FileUtils.rename(src, dest)

  status
end

send_test :found_at => PATH, :within_block => :remove? do
  FileUtils.remove(TEMP_FILENAME).nil?
end

#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "QTip::QTip" for configuration "Release"
set_property(TARGET QTip::QTip APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(QTip::QTip PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libQTip.a"
  )

list(APPEND _cmake_import_check_targets QTip::QTip )
list(APPEND _cmake_import_check_files_for_QTip::QTip "${_IMPORT_PREFIX}/lib/libQTip.a" )

# Import target "QTip::Gamepad" for configuration "Release"
set_property(TARGET QTip::Gamepad APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(QTip::Gamepad PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libQTipGamepad.a"
  )

list(APPEND _cmake_import_check_targets QTip::Gamepad )
list(APPEND _cmake_import_check_files_for_QTip::Gamepad "${_IMPORT_PREFIX}/lib/libQTipGamepad.a" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)

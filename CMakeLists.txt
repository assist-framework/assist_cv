add_subdirectory(assist_cv)

find_package(assist_imgui QUIET)
if(assist_imgui_FOUND)
    add_subdirectory(assist_cv_widget)
endif()
#

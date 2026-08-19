# Locate GStreamer 1.x (gstreamer-1.0, video) and GLib.
# Windows: GSTREAMER_1_0_ROOT_MSVC_X86_64 or GSTREAMER_1_0_ROOT_MINGW_X86_64
# Linux: pkg-config

function(flux_find_gstreamer)
  if(WIN32)
    if(NOT GST_ROOT)
      if(DEFINED ENV{GSTREAMER_1_0_ROOT_MSVC_X86_64})
        set(GST_ROOT "$ENV{GSTREAMER_1_0_ROOT_MSVC_X86_64}")
      elseif(DEFINED ENV{GSTREAMER_1_0_ROOT_MINGW_X86_64})
        set(GST_ROOT "$ENV{GSTREAMER_1_0_ROOT_MINGW_X86_64}")
      endif()
    endif()
    if(NOT GST_ROOT)
      message(FATAL_ERROR "GStreamer not found. Set GSTREAMER_1_0_ROOT_MSVC_X86_64.")
    endif()
    set(GSTREAMER_INCLUDE_DIRS
      "${GST_ROOT}/include/gstreamer-1.0"
      "${GST_ROOT}/include/glib-2.0"
      "${GST_ROOT}/lib/glib-2.0/include"
      PARENT_SCOPE)
    set(GSTREAMER_LIBRARY_DIRS "${GST_ROOT}/lib" PARENT_SCOPE)
    set(GSTREAMER_LIBRARIES
      gstreamer-1.0 gstvideo-1.0 gobject-2.0 glib-2.0
      PARENT_SCOPE)
    set(GSTREAMER_FOUND TRUE PARENT_SCOPE)
  else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(GST REQUIRED gstreamer-1.0 gstreamer-video-1.0)
    set(GSTREAMER_INCLUDE_DIRS ${GST_INCLUDE_DIRS} PARENT_SCOPE)
    set(GSTREAMER_LIBRARY_DIRS ${GST_LIBRARY_DIRS} PARENT_SCOPE)
    set(GSTREAMER_LIBRARIES ${GST_LIBRARIES} PARENT_SCOPE)
    set(GSTREAMER_FOUND TRUE PARENT_SCOPE)
  endif()
endfunction()

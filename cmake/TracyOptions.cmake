function(enable_tracy TARGET_NAME)
  if(ENABLE_TRACY)
    target_compile_definitions(${TARGET_NAME} PRIVATE TRACY_ENABLE TRACY_ON_DEMAND)
    target_link_libraries(${TARGET_NAME} PRIVATE TracyClient)
    # Add both include roots so #include <Tracy.hpp> and <tracy/Tracy.hpp> work
    target_include_directories(${TARGET_NAME} PRIVATE
      ${PROJECT_SOURCE_DIR}/third_party/tracy/public
      ${PROJECT_SOURCE_DIR}/third_party/tracy/public/tracy
    )
  endif()
  if(ALLOC_TRACKING)
    target_compile_definitions(${TARGET_NAME} PRIVATE ALLOC_TRACKING)
  endif()
endfunction()

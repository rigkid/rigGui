file(READ "${CMAKE_CURRENT_LIST_DIR}/pack.json" PACK_JSON)
string(JSON PACK_NAME GET "${PACK_JSON}" name)

if(NOT TARGET rigComponent)
	if(DEFINED RIGKIT_ROOT AND NOT RIGKIT_ROOT STREQUAL "")
		set(_rigComponent_dir "${RIGKIT_ROOT}/packs/rigComponent")
	else()
		set(_rigComponent_dir "${CMAKE_SOURCE_DIR}/packs/rigComponent")
	endif()
	if(EXISTS "${_rigComponent_dir}/CMakeLists.txt")
		add_subdirectory("${_rigComponent_dir}" "${CMAKE_BINARY_DIR}/packs/rigComponent")
	else()
		message(FATAL_ERROR "rigGui requires rigComponent under packs/rigComponent")
	endif()
endif()

add_library(${PACK_NAME} STATIC
	src/rigGui.cpp
	src/rigGui.h
	src/GuiShell.cpp
	src/GuiShell.h
	src/CommandRegistry.cpp
	src/CommandRegistry.h
	src/SurfaceRegistry.cpp
	src/SurfaceRegistry.h
	src/GuiJson.cpp
	src/GuiJson.h
	src/ActiveContext.h
	src/PanelIds.h
	src/LayerModel.h
	src/UiSerializers.cpp
	src/UiSerializers.h
)
target_link_libraries(${PACK_NAME} PUBLIC rigkit rigComponent)
target_include_directories(${PACK_NAME} PUBLIC
	$<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/src>
)
message(STATUS "Configured pack: ${PACK_NAME} (toolkit-free GUI shell)")

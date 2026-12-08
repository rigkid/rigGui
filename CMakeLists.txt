file(READ "${CMAKE_CURRENT_LIST_DIR}/pack.json" PACK_JSON)
string(JSON PACK_NAME GET "${PACK_JSON}" name)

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
)
target_link_libraries(${PACK_NAME} PUBLIC rigkit)
target_include_directories(${PACK_NAME} PUBLIC
	$<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/src>
)
message(STATUS "Configured pack: ${PACK_NAME} (toolkit-free GUI shell)")

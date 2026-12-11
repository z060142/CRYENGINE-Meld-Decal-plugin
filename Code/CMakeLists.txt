cmake_minimum_required (VERSION 3.14)

# Follows the CMakeLists.txt the engine generates for a C++ project (Tools/CryVersionSelector/crysolutiongenerator.py).
# The engine source is only read: pass its folder with -DCRYENGINE_DIR=<folder>, see the README.
set(CRYENGINE_DIR "" CACHE PATH "CRYENGINE 5.7.1 root directory.")
if(NOT CRYENGINE_DIR)
	message(FATAL_ERROR "CRYENGINE_DIR is not set. Pass -DCRYENGINE_DIR=<CRYENGINE 5.7.1 root directory>.")
endif()
set(TOOLS_CMAKE_DIR "${CRYENGINE_DIR}/Tools/CMake")

set(PROJECT_BUILD 1)
set(PROJECT_DIR "${CMAKE_SOURCE_DIR}/../")

include("${TOOLS_CMAKE_DIR}/InitialSetup.cmake")
include("${TOOLS_CMAKE_DIR}/CommonOptions.cmake")

add_subdirectory("${CRYENGINE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/CRYENGINE")

include("${TOOLS_CMAKE_DIR}/Configure.cmake")
start_sources()

sources_platform(ALL)
add_sources("Code_uber.cpp"
	PROJECTS MeldDecal
	SOURCE_GROUP "Root"
		"MeldDecalComponent.cpp"
		"MeldDecalRenderNode.cpp"
		"Plugin.cpp"
		"StdAfx.cpp"
		"MeldDecalComponent.h"
		"MeldDecalRenderNode.h"
		"Plugin.h"
		"resource.h"
		"StdAfx.h"
)
end_sources()

CryGameModule(MeldDecal FORCE_SHARED PCH "StdAfx.cpp" SOLUTION_FOLDER "Project")

target_include_directories(${THIS_PROJECT}
PRIVATE
	"${CRYENGINE_DIR}/Code/CryEngine/CryCommon"
	# for resource.h, which the generated resource script includes
	"${CMAKE_CURRENT_SOURCE_DIR}"
)

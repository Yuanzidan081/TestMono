set(SAMPLE_TARGET TestMono)
set(MONO_FRAMEWORK_VERSION "net_4_x-win32")
set(MONO_FRAMEWORK_DIR "${TESTMONO_LIB_DIR}/mono/${MONO_FRAMEWORK_VERSION}")
set(MONO_FRAMEWORK_OUTPUT_DIR "${CMAKE_BINARY_DIR}/lib/mono/${MONO_FRAMEWORK_VERSION}")

add_executable(${SAMPLE_TARGET}
	src/main.cpp
)

target_include_directories(${SAMPLE_TARGET} PRIVATE
	${TESTMONO_INCLUDE_DIR}
)

target_link_directories(${SAMPLE_TARGET} PRIVATE
	${TESTMONO_LIB_DIR}
)

target_link_libraries(${SAMPLE_TARGET} PRIVATE
	mono-2.0-bdwgc.dll
)

add_custom_command(TARGET ${SAMPLE_TARGET} POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_if_different
		"${TESTMONO_RESOURCE_DIR}/TestCSLib.dll"
		$<TARGET_FILE_DIR:${SAMPLE_TARGET}>
)

add_custom_command(TARGET ${SAMPLE_TARGET} POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_if_different
		"${TESTMONO_RESOURCE_DIR}/mono-2.0-bdwgc.dll"
		$<TARGET_FILE_DIR:${SAMPLE_TARGET}>
)

add_custom_command(TARGET ${SAMPLE_TARGET} POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E make_directory ${MONO_FRAMEWORK_OUTPUT_DIR}
	COMMAND ${CMAKE_COMMAND} -E copy_directory
		${MONO_FRAMEWORK_DIR}
		${MONO_FRAMEWORK_OUTPUT_DIR}
	COMMENT "Copying Mono framework assemblies to ${MONO_FRAMEWORK_OUTPUT_DIR}"
)

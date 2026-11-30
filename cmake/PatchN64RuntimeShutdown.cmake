# Work around a shutdown race in the pinned N64ModernRuntime revision.
#
# ultramodern::quit() is called before the runtime has joined the game threads.
# Clearing current_game there races with game-thread code that still reads the
# selected game id during teardown. The game id is immutable after Start Game,
# so keep it alive until process exit instead of resetting it during shutdown.

set(runtime_recomp_source "${CMAKE_SOURCE_DIR}/lib/N64ModernRuntime/librecomp/src/recomp.cpp")

if(NOT EXISTS "${runtime_recomp_source}")
    message(FATAL_ERROR "N64ModernRuntime source was not found at ${runtime_recomp_source}")
endif()

file(READ "${runtime_recomp_source}" runtime_recomp_contents)

if(runtime_recomp_contents MATCHES "Keep current_game alive until shutdown joins the game threads")
    message(STATUS "N64ModernRuntime shutdown lifetime fix is already applied")
else()
    set(old_shutdown_block [=[
    std::lock_guard<std::mutex> lock(current_game_mutex);
    current_game.reset();
]=])

    set(new_shutdown_block [=[
    // Keep current_game alive until shutdown joins the game threads. They may
    // still query the selected game id while renderer and audio resources drain.
]=])

    string(FIND "${runtime_recomp_contents}" "${old_shutdown_block}" shutdown_block_position)
    if(shutdown_block_position EQUAL -1)
        message(FATAL_ERROR "Could not locate the expected N64ModernRuntime quit() block. Review the runtime update before building.")
    endif()

    string(REPLACE "${old_shutdown_block}" "${new_shutdown_block}" runtime_recomp_contents "${runtime_recomp_contents}")
    file(WRITE "${runtime_recomp_source}" "${runtime_recomp_contents}")
    message(STATUS "Applied N64ModernRuntime shutdown lifetime fix")
endif()

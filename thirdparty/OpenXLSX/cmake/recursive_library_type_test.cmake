# SPDX-License-Identifier: BSD-3-Clause
# SPDX-FileCopyrightText: Copyright (c) 2025, Lars Uffmann <coding23@uffmann.name>
# BSD-3-Clause License
#
#   Copyright (c) 2025, Lars Uffmann <coding23@uffmann.name>
#
#   All rights reserved.
#
#   Redistribution and use in source and binary forms, with or without
#   modification, are permitted provided that the following conditions are met:
#   - Redistributions of source code must retain the above copyright
#     notice, this list of conditions and the following disclaimer.
#   - Redistributions in binary form must reproduce the above copyright
#     notice, this list of conditions and the following disclaimer in the
#     documentation and/or other materials provided with the distribution.
#   - Neither the name of the author nor the
#     names of any contributors may be used to endorse or promote products
#     derived from this software without specific prior written permission.
#
#   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
#   ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
#   WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
#   DISCLAIMED. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY
#   DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
#   (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
#   LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
#   ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
#   (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
#   SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
#
#

# Function: recursive_library_type_test
# Purpose: test what library types a target is linking to, recurse into subtargets for INTERFACE_LIBRARY types
# Parameters:
#   TARGET_NAME     test this library target
# Returns:
#   ${TARGET_NAME}_HAS_STATIC   (PARENT_SCOPE): TRUE if at least one static library is linked
#   ${TARGET_NAME}_HAS_SHARED   (PARENT_SCOPE): TRUE if at least one shared library is linked
# Author:     Lars Uffmann (coding23@uffmann.name)
function(recursive_library_type_test TARGET_NAME PREFIX)
    set(_has_static FALSE)
    set(_has_shared FALSE)

    message( VERBOSE "      recursive_library_type_test:${PREFIX} TARGET ${TARGET_NAME}" )

    get_target_property(_type ${TARGET_NAME} TYPE)
    if("${_type}" STREQUAL "STATIC_LIBRARY")
        set(_has_static TRUE)
        message( DEBUG "      recursive_library_type_test:${PREFIX}   ${TARGET_NAME} is STATIC_LIBRARY" )
    elseif("${_type}" STREQUAL "SHARED_LIBRARY")
        set(_has_shared TRUE)
        message( DEBUG "      recursive_library_type_test:${PREFIX}   ${TARGET_NAME} is SHARED_LIBRARY" )
    elseif("${_type}" STREQUAL "INTERFACE_LIBRARY")
        get_target_property(_links ${TARGET_NAME} INTERFACE_LINK_LIBRARIES)
        message( DEBUG "      recursive_library_type_test:${PREFIX}   ${TARGET_NAME} is INTERFACE_LIBRARY, INTERFACE_LINK_LIBRARIES is ${_links}" )
        foreach(_link IN LISTS _links)
            if(TARGET ${_link})
                recursive_library_type_test( ${_link} "  ${PREFIX}" ) # recurse
                if(${_link}_HAS_STATIC)
                    set(_has_static TRUE)
                    message( DEBUG "      recursive_library_type_test:${PREFIX}   recursion found a static lib in ${_link}" )
                endif()
                if(${_link}_HAS_SHARED)
                    set(_has_shared TRUE)
                    message( DEBUG "      recursive_library_type_test:${PREFIX}   recursion found a shared lib in ${_link}" )
                endif()
                # message( DEBUG "   ${_link}_HAS_STATIC is ${${_link}_HAS_STATIC}, ${_link}_HAS_SHARED is ${${_link}_HAS_SHARED}" )
            elseif(IS_ABSOLUTE "${_link}")
                # _link is a path: check extension (.a/.lib => static; .so/.dylib/.dll => shared)
                message( FATAL_ERROR "recursive_library_type_test:${PREFIX}   absolute: ${_link} - still need to address this" )
            else()
                # _link might be a linker name (-lfoo) or generator expression; handle below
                message( FATAL_ERROR "recursive_library_type_test:${PREFIX}   linker name? ${_link} - still need to address this" )
            endif()
        endforeach()
    else()
    endif()

    message( VERBOSE "      recursive_library_type_test:${PREFIX} TARGET ${TARGET_NAME} _has_static is ${_has_static}, _has_shared is ${_has_shared}" )
    set(${TARGET_NAME}_HAS_STATIC ${_has_static} PARENT_SCOPE)
    set(${TARGET_NAME}_HAS_SHARED ${_has_shared} PARENT_SCOPE)
endfunction()
# End of Function: recursive_library_type_test

# Copyright 2020 Free Software Foundation, Inc.
#
# This file is part of GNU Radio
#
# GNU Radio is free software; you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 3, or (at your option)
# any later version.
#
# GNU Radio is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with GNU Radio; see the file COPYING.  If not, write to
# the Free Software Foundation, Inc., 51 Franklin Street,
# Boston, MA 02110-1301, USA.

########################################################################
# Check if there is C++ code at all
########################################################################
if(NOT wifi_dsss_sources)
    MESSAGE(STATUS "No C++ sources... skipping python bindings")
    return()
endif(NOT wifi_dsss_sources)

########################################################################
# Python Bindings
########################################################################
list(APPEND wifi_dsss_python_files
    ppdu_prefixer_python.cc
    ppdu_chip_mapper_bc_python.cc
    chip_sync_c_python.cc
    python_bindings.cc)

pybind11_add_module(wifi_dsss_python ${wifi_dsss_python_files})

target_include_directories(wifi_dsss_python PUBLIC
    ${CMAKE_SOURCE_DIR}/lib
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_BINARY_DIR}/lib
    ${CMAKE_BINARY_DIR}/include
    ${pybind11_INCLUDE_DIRS}
)

target_link_libraries(wifi_dsss_python PUBLIC
    gnuradio-wifi_dsss
)

install(TARGETS wifi_dsss_python
    DESTINATION ${GR_PYTHON_DIR}/wifi_dsss
    COMPONENT pythonapi
)

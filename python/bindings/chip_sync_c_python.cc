/*
 * Copyright 2020 Free Software Foundation, Inc.
 *
 * This file is part of GNU Radio
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 */

#include <pybind11/complex.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

namespace py = pybind11;

#include <wifi_dsss/chip_sync_c.h>
// clang-format off
#include "docstrings/pydoc_macros.h"
#include "docstrings/chip_sync_c_pydoc_template.h"
// clang-format on

void bind_chip_sync_c(py::module& m)
{
    using chip_sync_c = ::gr::wifi_dsss::chip_sync_c;

    py::class_<chip_sync_c,
               gr::block,
               gr::basic_block,
               std::shared_ptr<chip_sync_c>>(
        m, "chip_sync_c", D(chip_sync_c))

        .def(py::init(&chip_sync_c::make),
             py::arg("longPre"),
             py::arg("threshold"),
             D(chip_sync_c, make))

        .def("set_preamble_type",
             &chip_sync_c::set_preamble_type,
             py::arg("islong"),
             D(chip_sync_c, set_preamble_type))

        ;
}

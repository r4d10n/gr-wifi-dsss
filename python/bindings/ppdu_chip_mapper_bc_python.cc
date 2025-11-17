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

#include <wifi_dsss/ppdu_chip_mapper_bc.h>
// clang-format off
#include "docstrings/pydoc_macros.h"
#include "docstrings/ppdu_chip_mapper_bc_pydoc_template.h"
// clang-format on

void bind_ppdu_chip_mapper_bc(py::module& m)
{
    using ppdu_chip_mapper_bc = ::gr::wifi_dsss::ppdu_chip_mapper_bc;

    py::class_<ppdu_chip_mapper_bc,
               gr::block,
               gr::basic_block,
               std::shared_ptr<ppdu_chip_mapper_bc>>(
        m, "ppdu_chip_mapper_bc", D(ppdu_chip_mapper_bc))

        .def(py::init(&ppdu_chip_mapper_bc::make),
             py::arg("lentag"),
             D(ppdu_chip_mapper_bc, make))

        ;
}

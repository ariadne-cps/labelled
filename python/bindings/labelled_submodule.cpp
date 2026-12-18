/***************************************************************************
 *            python/bindings/labelled_submodule.cpp
 *
 *  Copyright  2026  Luca Geretti
 *
 ****************************************************************************/

/*
 *  This file is part of Ariadne Labelled.
 *
 *  Ariadne Labelled is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  Ariadne Labelled is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with Ariadne Labelled. If not, see <https://www.gnu.org/licenses/>.
 */

/** @file python/bindings/labelled_submodule.cpp
 *  @brief Export labelled types and operations to Python.
 */

#include "labelled/labelled_set.hpp"
#include "pybind11.hpp"

#include "function-utilities.hpp"

using namespace Ariadne;

void labelled_submodule(pybind11::module& module) {
    using LabelledRealBox = LabelledBox<RealInterval>;
    pybind11::class_<LabelledRealBox> labelled_real_box_class(module, "LabelledRealBox");
    labelled_real_box_class.def(pybind11::init<RealSpace, RealBox>());
    labelled_real_box_class.def("dimension", &LabelledRealBox::dimension);
    labelled_real_box_class.def("__str__", &__cstr__<LabelledRealBox>);
    labelled_real_box_class.def("__repr__", &__cstr__<LabelledRealBox>);

    using LabelledFloatDPUpperBox = LabelledBox<FloatDPUpperInterval>;
    pybind11::class_<LabelledFloatDPUpperBox> labelled_floatdp_upper_box_class(module, "LabelledFloatDPUpperBox");
    labelled_floatdp_upper_box_class.def("__getitem__", &LabelledFloatDPUpperBox::operator[]);
    labelled_floatdp_upper_box_class.def("__str__", &__cstr__<LabelledFloatDPUpperBox>);
}

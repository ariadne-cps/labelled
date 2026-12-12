/***************************************************************************
 *            tests/test_labelled_mapping.cpp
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
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with Ariadne Labelled.  If not, see <https://www.gnu.org/licenses/>.
 */

/** @file tests/test_labelled_mapping.cpp
 *  @brief Verify mappings carrying argument and result variable spaces.
 */

#include "function/taylor_function.hpp"
#include "symbolic/space.hpp"

#include "ariadne-labelled.hpp"
#include "ariadne-testing.hpp"

using namespace Ariadne;

class TestLabelledMapping : public Ariadne::Testing::ContextFixture {
  public:
    using ContextFixture::ContextFixture;

    Void test_spaces_and_function() {
        const RealVariable x("x");
        const RealVariable y("y");
        const RealVariable z("z");
        const RealSpace argument_space({x, y});
        const RealSpace result_space({z});
        const auto q = EffectiveScalarMultivariateFunction::coordinates(2u);
        const EffectiveVectorMultivariateFunction mapping({q[0u] + q[1u]});

        const LabelledMapping labelled(argument_space, mapping, result_space);
        ARIADNE_TESTING_EXPECT_EQUAL(labelled.argument_space(), argument_space);
        ARIADNE_TESTING_EXPECT_EQUAL(labelled.result_space(), result_space);
        ARIADNE_TESTING_EXPECT_EQUAL(labelled.argument_space().variables(),
                                     argument_space.variables());
        ARIADNE_TESTING_EXPECT_EQUAL(labelled.result_space().variables(),
                                     result_space.variables());
        ARIADNE_TESTING_PROVE(labelled.mapping().argument_size() == 2u);
        ARIADNE_TESTING_PROVE(labelled.function().result_size() == 1u);
        const Vector<EffectiveNumber> point({EffectiveNumber(1u), EffectiveNumber(2u)});
        ARIADNE_TESTING_EXPECT_EQUAL(labelled.mapping()(point)[0u], EffectiveNumber(3u));
    }
};

int main(int argc, char** argv) {
    ARIADNE_TESTING_SUITE("test_labelled_mapping");
    ARIADNE_TESTING_ADD_TEST(TestLabelledMapping, test_spaces_and_function);
    return Ariadne::Testing::run_suite(ariadne_test_suite, argc, argv);
}

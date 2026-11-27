/*
SPDX-License-Identifier: BSD-3-Clause
SPDX-FileCopyrightText: Copyright (c) 2018, Kenneth Troldal Balslev

   ____                               ____      ___ ____       ____  ____      ___
  6MMMMb                              `MM(      )M' `MM'      6MMMMb\`MM(      )M'
 8P    Y8                              `MM.     d'   MM      6M'    ` `MM.     d'
6M      Mb __ ____     ____  ___  __    `MM.   d'    MM      MM        `MM.   d'
MM      MM `M6MMMMb   6MMMMb `MM 6MMb    `MM. d'     MM      YM.        `MM. d'
MM      MM  MM'  `Mb 6M'  `Mb MMM9 `Mb    `MMd       MM       YMMMMb     `MMd
MM      MM  MM    MM MM    MM MM'   MM     dMM.      MM           `Mb     dMM.
MM      MM  MM    MM MMMMMMMM MM    MM    d'`MM.     MM            MM    d'`MM.
YM      M9  MM    MM MM       MM    MM   d'  `MM.    MM            MM   d'  `MM.
 8b    d8   MM.  ,M9 YM    d9 MM    MM  d'    `MM.   MM    / L    ,M9  d'    `MM.
  YMMMM9    MMYMMM9   YMMMM9 _MM_  _MM_M(_    _)MM_ _MMMMMMM MYMMMM9 _M(_    _)MM_
            MM
            MM
           _MM_

  Copyright (c) 2018, Kenneth Troldal Balslev

  All rights reserved.

  Redistribution and use in source and binary forms, with or without
  modification, are permitted provided that the following conditions are met:
  - Redistributions of source code must retain the above copyright
    notice, this list of conditions and the following disclaimer.
  - Redistributions in binary form must reproduce the above copyright
    notice, this list of conditions and the following disclaimer in the
    documentation and/or other materials provided with the distribution.
  - Neither the name of the author nor the
    names of any contributors may be used to endorse or promote products
    derived from this software without specific prior written permission.

  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
  ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  DISCLAIMED. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY
  DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
  (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
  LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
  ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
  (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
  SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

 */

//
// Created by Kenneth Balslev on 19/09/2021.
//

#include <OpenXLSX.hpp>
#include <catch.hpp>
#include <fstream>

using namespace OpenXLSX;

TEST_CASE("XLCellReference Tests", "[XLCell]")
{
    SECTION("Constructors") {

        auto ref = XLCellReference();
        REQUIRE(ref.address() == "A1");
        REQUIRE(ref.row() == 1);
        REQUIRE(ref.column() == 1);

        ref = XLCellReference("B2");
        REQUIRE(ref.address() == "B2");
        REQUIRE(ref.row() == 2);
        REQUIRE(ref.column() == 2);

        ref = XLCellReference(3,3);
        REQUIRE(ref.address() == "C3");
        REQUIRE(ref.row() == 3);
        REQUIRE(ref.column() == 3);

        ref = XLCellReference(4, "D");
        REQUIRE(ref.address() == "D4");
        REQUIRE(ref.row() == 4);
        REQUIRE(ref.column() == 4);

        ref = XLCellReference("AA1");
        REQUIRE(ref.address() == "AA1");
        REQUIRE(ref.row() == 1);
        REQUIRE(ref.column() == 27);

        ref = XLCellReference(1,27);
        REQUIRE(ref.address() == "AA1");
        REQUIRE(ref.row() == 1);
        REQUIRE(ref.column() == 27);

        ref = XLCellReference("XFD1");
        REQUIRE(ref.address() == "XFD1");
        REQUIRE(ref.row() == 1);
        REQUIRE(ref.column() == MAX_COLS);

        ref = XLCellReference("A1048576");
        REQUIRE(ref.address() == "A1048576");
        REQUIRE(ref.row() == MAX_ROWS);
        REQUIRE(ref.column() == 1);

        REQUIRE_THROWS(XLCellReference(0,0));
        REQUIRE_THROWS(XLCellReference("XFE1"));
        REQUIRE_THROWS(XLCellReference("A1048577"));
        REQUIRE_THROWS(XLCellReference(MAX_ROWS + 1,MAX_COLS + 1));
        REQUIRE_THROWS(XLCellReference(MAX_ROWS + 1,"XFE"));

        ref = XLCellReference("B2");
        auto c_ref = ref;
        REQUIRE(c_ref.address() == "B2");
        REQUIRE(c_ref.row() == 2);
        REQUIRE(c_ref.column() == 2);

        ref = XLCellReference("C3");
        c_ref = ref;
        REQUIRE(c_ref.address() == "C3");
        REQUIRE(c_ref.row() == 3);
        REQUIRE(c_ref.column() == 3);

        ref = XLCellReference("B2");
        auto m_ref = std::move(ref);
        REQUIRE(m_ref.address() == "B2");
        REQUIRE(m_ref.row() == 2);
        REQUIRE(m_ref.column() == 2);

        ref = XLCellReference("C3");
        m_ref = std::move(ref);
        REQUIRE(m_ref.address() == "C3");
        REQUIRE(m_ref.row() == 3);
        REQUIRE(m_ref.column() == 3);

    }

    SECTION("Increment and Decrement") {

        auto ref = XLCellReference();
        REQUIRE(ref.address() == "A1");
        REQUIRE(ref.row() == 1);
        REQUIRE(ref.column() == 1);

        ++ref;
        REQUIRE(ref.address() == "B1");
        REQUIRE(ref.row() == 1);
        REQUIRE(ref.column() == 2);

        ref++;
        REQUIRE(ref.address() == "C1");
        REQUIRE(ref.row() == 1);
        REQUIRE(ref.column() == 3);

        --ref;
        REQUIRE(ref.address() == "B1");
        REQUIRE(ref.row() == 1);
        REQUIRE(ref.column() == 2);

        ref--;
        REQUIRE(ref.address() == "A1");
        REQUIRE(ref.row() == 1);
        REQUIRE(ref.column() == 1);

        --ref;
        REQUIRE(ref.address() == "XFD1048576");
        REQUIRE(ref.row() == MAX_ROWS);
        REQUIRE(ref.column() == MAX_COLS);

        ++ref;
        REQUIRE(ref.address() == "A1");
        REQUIRE(ref.row() == 1);
        REQUIRE(ref.column() == 1);

        ref = XLCellReference(1, MAX_COLS);

        ++ref;
        REQUIRE(ref.address() == "A2");
        REQUIRE(ref.row() == 2);
        REQUIRE(ref.column() == 1);

        --ref;
        REQUIRE(ref.address() == "XFD1");
        REQUIRE(ref.row() == 1);
        REQUIRE(ref.column() == MAX_COLS);


    }

    SECTION("Comparison operators") {

        auto ref1 = XLCellReference("B2");
        auto ref2 = XLCellReference("B2");
        auto ref3 = XLCellReference("C3");

        REQUIRE(ref1 == ref2);
        REQUIRE_FALSE(ref1 == ref3);
        REQUIRE(ref1 != ref3);
        REQUIRE_FALSE(ref1 != ref2);
        REQUIRE(ref1 < ref3);
        REQUIRE_FALSE(ref1 > ref3);
        REQUIRE(ref3 > ref1);
        REQUIRE_FALSE(ref3 < ref1);
        REQUIRE(ref1 <= ref2);
        REQUIRE(ref1 <= ref3);
        REQUIRE_FALSE(ref3 <= ref1);
        REQUIRE(ref2 >= ref1);
        REQUIRE(ref3 >= ref1);
        REQUIRE_FALSE(ref1 >= ref3);
    }
}

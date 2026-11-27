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
// Created by Troldal on 2019-01-12.
//

#include <OpenXLSX.hpp>
#include <catch.hpp>
#include <fstream>

using namespace OpenXLSX;

TEST_CASE("XLCell Tests", "[XLCell]")
{
    SECTION("Default Constructor")
    {
        XLCell cell;
        REQUIRE_FALSE(cell);
        REQUIRE_THROWS(cell.cellReference());
        REQUIRE_FALSE(cell.hasFormula());
        REQUIRE_THROWS(cell.formula());
        REQUIRE_THROWS(cell.formula().set("=1+1"));
        REQUIRE_THROWS(cell.value());

        const auto copy = cell;
        REQUIRE_FALSE(copy);
        REQUIRE_THROWS(copy.cellReference());
        REQUIRE_FALSE(copy.hasFormula());
        REQUIRE_THROWS(copy.formula());
        REQUIRE_THROWS(copy.value());


    }

    SECTION("Create from worksheet")
    {
        XLDocument doc;
        doc.create("./testXLCell.xlsx", XLForceOverwrite);
        XLWorksheet wks = doc.workbook().sheet(1);
        auto cell = wks.cell("A1");
        cell.value() = 42;

        REQUIRE(cell);
        REQUIRE(cell.cellReference().address() == "A1");
        REQUIRE_FALSE(cell.hasFormula());
        REQUIRE(cell.value().get<int>() == 42);

    }

    SECTION("Copy constructor")
    {
        XLDocument doc;
        doc.create("./testXLCell.xlsx", XLForceOverwrite);
        XLWorksheet wks = doc.workbook().sheet(1);
        auto cell = wks.cell("A1");
        cell.value() = 42;

        auto copy = cell;

        REQUIRE(copy);
        REQUIRE(copy.cellReference().address() == "A1");
        REQUIRE_FALSE(copy.hasFormula());
        REQUIRE(copy.value().get<int>() == 42);

    }

    SECTION("Move constructor")
    {
        XLDocument doc;
        doc.create("./testXLCell.xlsx", XLForceOverwrite);
        XLWorksheet wks = doc.workbook().sheet(1);
        auto cell = wks.cell("A1");
        cell.value() = 42;

        XLCell copy = std::move(cell);

        REQUIRE(copy);
        REQUIRE(copy.cellReference().address() == "A1");
        REQUIRE_FALSE(copy.hasFormula());
        REQUIRE(copy.value().get<int>() == 42);

    }

    SECTION("Copy assignment operator")
    {
        XLDocument doc;
        doc.create("./testXLCell.xlsx", XLForceOverwrite);
        XLWorksheet wks = doc.workbook().sheet(1);
        auto cell = wks.cell("A1");
        cell.value() = 42;

        XLCell copy;
        copy = cell;

        REQUIRE(copy);
        REQUIRE(copy.cellReference().address() == "A1");
        REQUIRE_FALSE(copy.hasFormula());
        REQUIRE(copy.value().get<int>() == 42);

    }

    SECTION("Move assignment operator")
    {
        XLDocument doc;
        doc.create("./testXLCell.xlsx", XLForceOverwrite);
        XLWorksheet wks = doc.workbook().sheet(1);
        auto cell = wks.cell("A1");
        cell.value() = 42;

        XLCell copy;
        copy = std::move(cell);

        REQUIRE(copy);
        REQUIRE(copy.cellReference().address() == "A1");
        REQUIRE_FALSE(copy.hasFormula());
        REQUIRE(copy.value().get<int>() == 42);



    }

    SECTION("Setters and Getters")
    {
        XLDocument doc;
        doc.create("./testXLCell.xlsx", XLForceOverwrite);
        XLWorksheet wks = doc.workbook().sheet(1);
        auto cell = wks.cell("A1");
        cell.formula().set("=1+1");
        cell.value() = 42;

        REQUIRE(cell.hasFormula());
        REQUIRE(cell.formula().get() == "=1+1");
        REQUIRE(cell.value().get<int>() == 42);


        const auto copy = cell;
        REQUIRE(copy.hasFormula());
        REQUIRE(copy.formula().get() == "=1+1");
        REQUIRE(copy.value().get<int>() == 42);

    }

    SECTION("Relational operators")
    {
        auto doc = XLDocument();
        doc.create("./testXLCell.xlsx", XLForceOverwrite);
        auto wks = doc.workbook().worksheet("Sheet1");

        auto cell1 = wks.cell("B2");
        auto cell2 = wks.cell("B2");
        auto cell3 = wks.cell("C3");

        REQUIRE(cell1 == cell2);
        REQUIRE_FALSE(cell1 == cell3);
        REQUIRE(cell1 != cell3);
        REQUIRE_FALSE(cell1 != cell2);
    }

    SECTION("Offset function")
    {
        auto doc = XLDocument();
        doc.create("./testXLCell.xlsx", XLForceOverwrite);
        auto wks = doc.workbook().worksheet("Sheet1");

        auto cell1 = wks.cell("B2");
        cell1.value() = "Value1";

        auto cell2 = cell1.offset(1,1);
        cell2.value() = "Value2";

        REQUIRE(cell1.value().get<std::string>() == "Value1");
        REQUIRE(cell2.value().get<std::string>() == "Value2");
        REQUIRE(cell2.cellReference().address() == "C3");

        doc.save();
    }

}

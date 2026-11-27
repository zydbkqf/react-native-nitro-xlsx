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

TEST_CASE("XLCellRange Tests", "[XLCellRange]")
{
    XLDocument doc;
    doc.create("./testXLCellRange.xlsx", XLForceOverwrite);
    auto wks = doc.workbook().worksheet("Sheet1");

    SECTION("Constructor")
    {
        auto rng = wks.range(XLCellReference("B2"), XLCellReference("D4"));
        for (auto cl : rng) cl.value() = "Value";
        doc.save();

        REQUIRE(wks.cell("B2").value().get<std::string>() == "Value");
        REQUIRE(wks.cell("C2").value().get<std::string>() == "Value");
        REQUIRE(wks.cell("D2").value().get<std::string>() == "Value");
        REQUIRE(wks.cell("B3").value().get<std::string>() == "Value");
        REQUIRE(wks.cell("C3").value().get<std::string>() == "Value");
        REQUIRE(wks.cell("D3").value().get<std::string>() == "Value");
        REQUIRE(wks.cell("B4").value().get<std::string>() == "Value");
        REQUIRE(wks.cell("C4").value().get<std::string>() == "Value");
        REQUIRE(wks.cell("D4").value().get<std::string>() == "Value");
    }

    SECTION("Copy Constructor")
    {
        auto rng = wks.range(XLCellReference("B2"), XLCellReference("D4"));
        for (auto cl : rng) cl.value() = "Value";
        doc.save();

        XLCellRange rng2 = rng;
        for (auto cl : rng2) cl.value() = "Value2";
        doc.save();

        REQUIRE(wks.cell("B2").value().get<std::string>() == "Value2");
        REQUIRE(wks.cell("C2").value().get<std::string>() == "Value2");
        REQUIRE(wks.cell("D2").value().get<std::string>() == "Value2");
        REQUIRE(wks.cell("B3").value().get<std::string>() == "Value2");
        REQUIRE(wks.cell("C3").value().get<std::string>() == "Value2");
        REQUIRE(wks.cell("D3").value().get<std::string>() == "Value2");
        REQUIRE(wks.cell("B4").value().get<std::string>() == "Value2");
        REQUIRE(wks.cell("C4").value().get<std::string>() == "Value2");
        REQUIRE(wks.cell("D4").value().get<std::string>() == "Value2");
    }

    SECTION("Move Constructor")
    {
        auto rng = wks.range(XLCellReference("B2"), XLCellReference("D4"));
        for (auto cl : rng) cl.value() = "Value";
        doc.save();

        XLCellRange rng2 {std::move(rng)};
        for (auto cl : rng2) cl.value() = "Value3";
        doc.save();

        REQUIRE(wks.cell("B2").value().get<std::string>() == "Value3");
        REQUIRE(wks.cell("C2").value().get<std::string>() == "Value3");
        REQUIRE(wks.cell("D2").value().get<std::string>() == "Value3");
        REQUIRE(wks.cell("B3").value().get<std::string>() == "Value3");
        REQUIRE(wks.cell("C3").value().get<std::string>() == "Value3");
        REQUIRE(wks.cell("D3").value().get<std::string>() == "Value3");
        REQUIRE(wks.cell("B4").value().get<std::string>() == "Value3");
        REQUIRE(wks.cell("C4").value().get<std::string>() == "Value3");
        REQUIRE(wks.cell("D4").value().get<std::string>() == "Value3");
    }

    SECTION("Copy Assignment")
    {
        auto rng = wks.range(XLCellReference("B2"), XLCellReference("D4"));
        for (auto cl : rng) cl.value() = "Value";
        doc.save();

        XLCellRange rng2 = wks.range();
        rng2 = rng;
        for (auto cl : rng2) cl.value() = "Value4";
        doc.save();

        REQUIRE(wks.cell("B2").value().get<std::string>() == "Value4");
        REQUIRE(wks.cell("C2").value().get<std::string>() == "Value4");
        REQUIRE(wks.cell("D2").value().get<std::string>() == "Value4");
        REQUIRE(wks.cell("B3").value().get<std::string>() == "Value4");
        REQUIRE(wks.cell("C3").value().get<std::string>() == "Value4");
        REQUIRE(wks.cell("D3").value().get<std::string>() == "Value4");
        REQUIRE(wks.cell("B4").value().get<std::string>() == "Value4");
        REQUIRE(wks.cell("C4").value().get<std::string>() == "Value4");
        REQUIRE(wks.cell("D4").value().get<std::string>() == "Value4");
    }

    SECTION("Move Assignment")
    {
        auto rng = wks.range(XLCellReference("B2"), XLCellReference("D4"));
        for (auto cl : rng) cl.value() = "Value";
        doc.save();

        XLCellRange rng2 = wks.range();
        rng2 = std::move(rng);
        for (auto cl : rng2) cl.value() = "Value5";
        doc.save();

        REQUIRE(wks.cell("B2").value().get<std::string>() == "Value5");
        REQUIRE(wks.cell("C2").value().get<std::string>() == "Value5");
        REQUIRE(wks.cell("D2").value().get<std::string>() == "Value5");
        REQUIRE(wks.cell("B3").value().get<std::string>() == "Value5");
        REQUIRE(wks.cell("C3").value().get<std::string>() == "Value5");
        REQUIRE(wks.cell("D3").value().get<std::string>() == "Value5");
        REQUIRE(wks.cell("B4").value().get<std::string>() == "Value5");
        REQUIRE(wks.cell("C4").value().get<std::string>() == "Value5");
        REQUIRE(wks.cell("D4").value().get<std::string>() == "Value5");
    }

    SECTION("Functions")
    {
        auto rng = wks.range(XLCellReference("B2"), XLCellReference("D4"));
        for(auto iter = rng.begin(); iter != rng.end(); iter++)
            iter->value() = "Value";

        doc.save();

        REQUIRE(rng.numColumns() == 3);
        REQUIRE(rng.numRows() == 3);

        rng.clear();

        REQUIRE(wks.cell("B2").value().get<std::string>().empty());
        REQUIRE(wks.cell("C2").value().get<std::string>().empty());
        REQUIRE(wks.cell("D2").value().get<std::string>().empty());
        REQUIRE(wks.cell("B3").value().get<std::string>().empty());
        REQUIRE(wks.cell("C3").value().get<std::string>().empty());
        REQUIRE(wks.cell("D3").value().get<std::string>().empty());
        REQUIRE(wks.cell("B4").value().get<std::string>().empty());
        REQUIRE(wks.cell("C4").value().get<std::string>().empty());
        REQUIRE(wks.cell("D4").value().get<std::string>().empty());
    }

    SECTION("XLCellIterator")
    {
        auto rng = wks.range(XLCellReference("B2"), XLCellReference("D4"));
        for(auto iter = rng.begin(); iter != rng.end(); iter++)
            iter->value() = "Value";

        auto begin = rng.begin();
        REQUIRE(begin->cellReference().address() == "B2");

        auto iter2 = ++begin;
        REQUIRE(iter2->cellReference().address() == "C2");

        XLCellIterator iter3 = std::move(++begin) ;
        REQUIRE(iter3->cellReference().address() == "D2");

        auto iter4 = rng.begin();
        iter4 = ++iter3;
        REQUIRE(iter4->cellReference().address() == "B3");

        auto iter5 = rng.begin();
        iter5 = std::move(++iter3);
        REQUIRE(iter5->cellReference().address() == "C3");

        auto it1 = rng.begin();
        auto it2 = rng.begin();
        auto it3 = rng.end();

        REQUIRE(it1 == it2);
        REQUIRE_FALSE(it1 != it2);
        REQUIRE(it1 != it3);
        REQUIRE_FALSE(it1 == it3);

        REQUIRE(std::distance(it1, it3) == 9);

    }

}

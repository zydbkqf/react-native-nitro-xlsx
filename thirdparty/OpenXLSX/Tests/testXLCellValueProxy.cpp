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
// Created by Kenneth Balslev on 26/08/2021.
//

#include <OpenXLSX.hpp>
#include <catch.hpp>
#include <fstream>

using namespace OpenXLSX;

TEST_CASE("XLCellValueProxy Tests", "[XLCellValue]")
{
    SECTION("XLCellValueProxy conversion to XLCellValue (XLCellValue constructor)")
    {
        XLDocument doc;
        doc.create("./testXLCellValueProxy.xlsx",XLForceOverwrite);
        XLWorksheet wks = doc.workbook().sheet(1);

        {
            wks.cell("A1").value() = "Hello OpenXLSX!";
            XLCellValue value                  = wks.cell("A1").value();
            REQUIRE(value.type() == XLValueType::String);
            REQUIRE(value.typeAsString() == "string");
            REQUIRE(value.get<std::string>() == "Hello OpenXLSX!");
            REQUIRE_THROWS(value.get<int>());
            REQUIRE_THROWS(value.get<double>());
            REQUIRE_THROWS(value.get<bool>());
        }

        {
            wks.cell("A1").value() = 3.14159;
            XLCellValue value                  = wks.cell("A1").value();
            REQUIRE(value.type() == XLValueType::Float);
            REQUIRE(value.typeAsString() == "float");
            REQUIRE_THROWS(value.get<std::string>());
            REQUIRE_THROWS(value.get<int>());
            REQUIRE(value.get<double>() == 3.14159);
            REQUIRE_THROWS(value.get<bool>());
        }

        {
            wks.cell("A1").value() = 42;
            XLCellValue value      = wks.cell("A1").value();
            REQUIRE(value.type() == XLValueType::Integer);
            REQUIRE(value.typeAsString() == "integer");
            REQUIRE_THROWS(value.get<std::string>());
            REQUIRE(value.get<int>() == 42);
            REQUIRE_THROWS(value.get<double>());
            REQUIRE_THROWS(value.get<bool>());
        }

        {
            wks.cell("A1").value() = true;
            XLCellValue value = wks.cell("A1").value();
            REQUIRE(value.type() == XLValueType::Boolean);
            REQUIRE(value.typeAsString() == "boolean");
            REQUIRE_THROWS(value.get<std::string>());
            REQUIRE_THROWS(value.get<int>());
            REQUIRE_THROWS(value.get<double>());
            REQUIRE(value.get<bool>() == true);
        }
    }

    SECTION("XLCellValueProxy conversion to XLCellValue (XLCellValue assignment operator)")
    {
        XLCellValue value;
        XLDocument doc;
        doc.create("./testXLCellValueProxy.xlsx",XLForceOverwrite);
        XLWorksheet wks = doc.workbook().sheet(1);

        wks.cell("A1").value() = "Hello OpenXLSX!";
        value = wks.cell("A1").value();
        REQUIRE(value.type() == XLValueType::String);
        REQUIRE(value.typeAsString() == "string");
        REQUIRE(value.get<std::string>() == "Hello OpenXLSX!");
        REQUIRE_THROWS(value.get<int>());
        REQUIRE_THROWS(value.get<double>());
        REQUIRE_THROWS(value.get<bool>());

        wks.cell("A1").value() = 3.14159;
        value = wks.cell("A1").value();
        REQUIRE(value.type() == XLValueType::Float);
        REQUIRE(value.typeAsString() == "float");
        REQUIRE_THROWS(value.get<std::string>());
        REQUIRE_THROWS(value.get<int>());
        REQUIRE(value.get<double>() == 3.14159);
        REQUIRE_THROWS(value.get<bool>());

        wks.cell("A1").value() = 42;
        value = wks.cell("A1").value();
        REQUIRE(value.type() == XLValueType::Integer);
        REQUIRE(value.typeAsString() == "integer");
        REQUIRE_THROWS(value.get<std::string>());
        REQUIRE(value.get<int>() == 42);
        REQUIRE_THROWS(value.get<double>());
        REQUIRE_THROWS(value.get<bool>());

        wks.cell("A1").value() = true;
        value = wks.cell("A1").value();
        REQUIRE(value.type() == XLValueType::Boolean);
        REQUIRE(value.typeAsString() == "boolean");
        REQUIRE_THROWS(value.get<std::string>());
        REQUIRE_THROWS(value.get<int>());
        REQUIRE_THROWS(value.get<double>());
        REQUIRE(value.get<bool>() == true);

        wks.cell("A1").value().setError("#N/A");
        value = wks.cell("A1").value();
        REQUIRE(value.type() == XLValueType::Error);
        REQUIRE(value.typeAsString() == "error");
        REQUIRE(value.get<std::string>() == "#N/A");
        REQUIRE_THROWS(value.get<int>());
//        REQUIRE_THROWS(value.get<double>());
        REQUIRE_THROWS(value.get<bool>());

        wks.cell("A1").value().clear();
        value = wks.cell("A1").value();
        REQUIRE(value.type() == XLValueType::Empty);
        REQUIRE(value.typeAsString() == "empty");
        REQUIRE(value.get<std::string>().empty());
        REQUIRE_THROWS(value.get<int>());
        REQUIRE_THROWS(value.get<double>());
        REQUIRE_THROWS(value.get<bool>());

        wks.cell("A1").value() = std::numeric_limits<double>::quiet_NaN();
        value = wks.cell("A1").value();
        REQUIRE(value.type() == XLValueType::Error);
        REQUIRE(value.typeAsString() == "error");
        REQUIRE(value.get<std::string>() == "#NUM!");
        REQUIRE_THROWS(value.get<int>());
//        REQUIRE_THROWS(value.get<double>());
        REQUIRE_THROWS(value.get<bool>());

        wks.cell("A1").value() = std::numeric_limits<double>::infinity();
        value                  = wks.cell("A1").value();
        REQUIRE(value.type() == XLValueType::Error);
        REQUIRE(value.typeAsString() == "error");
        REQUIRE(value.get<std::string>() == "#NUM!");
        REQUIRE_THROWS(value.get<int>());
//        REQUIRE_THROWS(value.get<double>());
        REQUIRE_THROWS(value.get<bool>());
    }

    SECTION("XLCellValueProxy copy assignment")
    {
        XLCellValue value;
        XLDocument doc;
        doc.create("./testXLCellValueProxy.xlsx",XLForceOverwrite);
        XLWorksheet wks = doc.workbook().sheet(1);

        wks.cell("A1").value() = "Hello OpenXLSX!";
        wks.cell("A2").value() = wks.cell("A1").value();
        REQUIRE(wks.cell("A2").value().type() == XLValueType::String);
        REQUIRE(wks.cell("A2").value().typeAsString() == "string");
        REQUIRE(wks.cell("A2").value().get<std::string>() == "Hello OpenXLSX!");
        REQUIRE_THROWS(wks.cell("A2").value().get<int>());
        REQUIRE_THROWS(wks.cell("A2").value().get<double>());
        REQUIRE_THROWS(wks.cell("A2").value().get<bool>());

        wks.cell("A1").value() = 3.14159;
        wks.cell("A2").value() = wks.cell("A1").value();
        REQUIRE(wks.cell("A2").value().type() == XLValueType::Float);
        REQUIRE(wks.cell("A2").value().typeAsString() == "float");
        REQUIRE_THROWS(wks.cell("A2").value().get<std::string>());
        REQUIRE_THROWS(wks.cell("A2").value().get<int>());
        REQUIRE(wks.cell("A2").value().get<double>() == 3.14159);
        REQUIRE_THROWS(wks.cell("A2").value().get<bool>());

        wks.cell("A1").value() = 42;
        wks.cell("A2").value() = wks.cell("A1").value();
        REQUIRE(wks.cell("A2").value().type() == XLValueType::Integer);
        REQUIRE(wks.cell("A2").value().typeAsString() == "integer");
        REQUIRE_THROWS(wks.cell("A2").value().get<std::string>());
        REQUIRE(wks.cell("A2").value().get<int>() == 42);
        REQUIRE_THROWS(wks.cell("A2").value().get<double>());
        REQUIRE_THROWS(wks.cell("A2").value().get<bool>());

        wks.cell("A1").value() = true;
        wks.cell("A2").value() = wks.cell("A1").value();
        REQUIRE(wks.cell("A2").value().type() == XLValueType::Boolean);
        REQUIRE(wks.cell("A2").value().typeAsString() == "boolean");
        REQUIRE_THROWS(wks.cell("A2").value().get<std::string>());
        REQUIRE_THROWS(wks.cell("A2").value().get<int>());
        REQUIRE_THROWS(wks.cell("A2").value().get<double>());
        REQUIRE(wks.cell("A2").value().get<bool>() == true);

        wks.cell("A1").value().setError("#N/A");
        wks.cell("A2").value() = wks.cell("A1").value();
        REQUIRE(wks.cell("A2").value().type() == XLValueType::Error);
        REQUIRE(wks.cell("A2").value().typeAsString() == "error");
        REQUIRE(wks.cell("A2").value().get<std::string>() == "#N/A");
        REQUIRE_THROWS(wks.cell("A2").value().get<int>());
//        REQUIRE_THROWS(wks.cell("A2").value().get<double>());
        REQUIRE_THROWS(wks.cell("A2").value().get<bool>());

        wks.cell("A1").value().clear();
        wks.cell("A2").value() = wks.cell("A1").value();
        REQUIRE(wks.cell("A2").value().type() == XLValueType::Empty);
        REQUIRE(wks.cell("A2").value().typeAsString() == "empty");
        REQUIRE(wks.cell("A2").value().get<std::string>().empty());
        REQUIRE_THROWS(wks.cell("A2").value().get<int>());
        REQUIRE_THROWS(wks.cell("A2").value().get<double>());
        REQUIRE_THROWS(wks.cell("A2").value().get<bool>());

    }

    SECTION("XLCellValueProxy set functions")
    {
        XLCellValue value;
        XLDocument doc;
        doc.create("./testXLCellValueProxy.xlsx",XLForceOverwrite);
        XLWorksheet wks = doc.workbook().sheet(1);

        wks.cell("A2").value().set("Hello OpenXLSX!");
        REQUIRE(wks.cell("A2").value().type() == XLValueType::String);
        REQUIRE(wks.cell("A2").value().typeAsString() == "string");
        REQUIRE(wks.cell("A2").value().get<std::string>() == "Hello OpenXLSX!");
        REQUIRE_THROWS(wks.cell("A2").value().get<int>());
        REQUIRE_THROWS(wks.cell("A2").value().get<double>());
        REQUIRE_THROWS(wks.cell("A2").value().get<bool>());

        wks.cell("A2").value().set(3.14159);
        REQUIRE(wks.cell("A2").value().type() == XLValueType::Float);
        REQUIRE(wks.cell("A2").value().typeAsString() == "float");
        REQUIRE_THROWS(wks.cell("A2").value().get<std::string>());
        REQUIRE_THROWS(wks.cell("A2").value().get<int>());
        REQUIRE(wks.cell("A2").value().get<double>() == 3.14159);
        REQUIRE_THROWS(wks.cell("A2").value().get<bool>());

        wks.cell("A2").value().set(42);
        REQUIRE(wks.cell("A2").value().type() == XLValueType::Integer);
        REQUIRE(wks.cell("A2").value().typeAsString() == "integer");
        REQUIRE_THROWS(wks.cell("A2").value().get<std::string>());
        REQUIRE(wks.cell("A2").value().get<int>() == 42);
        REQUIRE_THROWS(wks.cell("A2").value().get<double>());
        REQUIRE_THROWS(wks.cell("A2").value().get<bool>());

        wks.cell("A2").value().set(true);
        REQUIRE(wks.cell("A2").value().type() == XLValueType::Boolean);
        REQUIRE(wks.cell("A2").value().typeAsString() == "boolean");
        REQUIRE_THROWS(wks.cell("A2").value().get<std::string>());
        REQUIRE_THROWS(wks.cell("A2").value().get<int>());
        REQUIRE_THROWS(wks.cell("A2").value().get<double>());
        REQUIRE(wks.cell("A2").value().get<bool>() == true);

        wks.cell("A2").value().setError("#N/A");
        REQUIRE(wks.cell("A2").value().type() == XLValueType::Error);
        REQUIRE(wks.cell("A2").value().typeAsString() == "error");
        REQUIRE(wks.cell("A2").value().get<std::string>() == "#N/A");
        REQUIRE_THROWS(wks.cell("A2").value().get<int>());
//        REQUIRE_THROWS(wks.cell("A2").value().get<double>());
        REQUIRE_THROWS(wks.cell("A2").value().get<bool>());

    }
}

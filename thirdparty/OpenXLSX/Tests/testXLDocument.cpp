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

/**
 * @brief The purpose of this test case is to test the creation of XLDocument objects. Each section section
 * tests document creation using a different method. In addition, saving, closing and copying is tested.
 */
TEST_CASE("XLDocument Tests", "[XLDocument]")
{
    std::string file    = "./testXLDocument.xlsx";
    std::string newfile = "./TestDocumentCreationNew.xlsx";

    /**
     * @test
     *
     * @details
     */
    SECTION("Create empty XLDocument, using default constructor")
    {
        XLDocument doc;
        REQUIRE_FALSE(doc);
    }

    //    /**
    //     * @test Create new document using the CreateDocument method.
    //     *
    //     * @details Creates an empty document and creates the excel file using the CreateDocument() member function.
    //     * Success is tested by checking if the file have been created on disk and that the DocumentName member function
    //     * returns the correct file name.
    //     */
    //    SECTION("Section 01A: Create new using CreateDocument()")
    //    {
    //        XLDocument doc;
    //        doc.create(file, XLForceOverwrite);
    //        std::ifstream f(file);
    //        REQUIRE(f.good());
    //        REQUIRE(doc.name() == file);
    //    }
    //
    //    /**
    //     * @brief Open an existing document using the constructor.
    //     *
    //     * @details Opens an existing document by passing the file name to the constructor.
    //     * Success is tested by checking that the DocumentName member function returns the correct file name.
    //     */
    //    SECTION("Section 01B: Open existing using Constructor")
    //    {
    //        XLDocument doc(file);
    //        REQUIRE(doc.name() == file);
    //    }
    //
    //    /**
    //     * @brief
    //     *
    //     * @details
    //     */
    //    SECTION("Section 01C: Open existing using openDocument()")
    //    {
    //        XLDocument doc;
    //        doc.open(file);
    //        REQUIRE(doc.name() == file);
    //    }
    //
    //    /**
    //     * @brief
    //     *
    //     * @details
    //     */
    //    SECTION("Section 01D: Save document using Save()")
    //    {
    //        XLDocument doc(file);
    //
    //        doc.save();
    //        std::ifstream n(file);
    //        REQUIRE(n.good());
    //        REQUIRE(doc.name() == file);
    //    }
    //
    //    /**
    //     * @brief
    //     *
    //     * @details
    //     */
    //    SECTION("Section 01E: Save document using SaveDocumentAs()")
    //    {
    //        XLDocument doc(file);
    //
    //        doc.saveAs(newfile);
    //        std::ifstream n(newfile);
    //        REQUIRE(n.good());
    //        REQUIRE(doc.name() == newfile);
    //    }
    //
    //    /**
    //     * @brief
    //     *
    //     * @details
    //     */
    //    SECTION("Section 01F: Copy construction")
    //    {
    //        XLDocument doc(file);
    //        XLDocument copy = doc;
    //
    //        REQUIRE(copy.name() == doc.name());
    //    }
    //
    //    /**
    //     * @brief
    //     *
    //     * @details
    //     */
    //    SECTION("Section 01G: Copy assignment")
    //    {
    //        XLDocument doc(file);
    //        XLDocument copy;
    //        copy = doc;
    //
    //        REQUIRE(copy.name() == doc.name());
    //    }
    //
    //    /**
    //     * @brief
    //     *
    //     * @details
    //     */
    //    SECTION("Section 01H: Move construction")
    //    {
    //        XLDocument doc(file);
    //        XLDocument copy = std::move(doc);
    //
    //        REQUIRE(copy.name() == file);
    //        REQUIRE_THROWS(doc.name() == file);
    //    }
    //
    //    /**
    //     * @brief
    //     *
    //     * @details
    //     */
    //    SECTION("Section 01I: Move assignment")
    //    {
    //        XLDocument doc(file);
    //        XLDocument copy;
    //        copy = std::move(doc);
    //
    //        REQUIRE(copy.name() == file);
    //        REQUIRE_THROWS(doc.name() == file);
    //    }
    //
    //    /**
    //     * @brief
    //     *
    //     * @details
    //     */
    //    SECTION("Section 01J: Close and Reopen")
    //    {
    //        XLDocument doc;
    //        doc.create(file, XLForceOverwrite);
    //        doc.close();
    //        REQUIRE_THROWS(doc.name() == file);
    //
    //        doc.open(file);
    //        REQUIRE(doc.name() == file);
    //    }
    //
    //    /**
    //     * @brief
    //     *
    //     * @details
    //     */
    //    SECTION("Section 01K: Reopen without closing")
    //    {
    //        XLDocument doc;
    //        doc.create(file, XLForceOverwrite);
    //
    //        doc.open(newfile);
    //        REQUIRE(doc.name() == newfile);
    //    }
    //
    //    /**
    //     * @brief
    //     *
    //     * @details
    //     */
    //    SECTION("Section 01L: Open document as const")
    //    {
    //        const XLDocument doc(file);
    //        REQUIRE(doc.name() == file);
    //    }
}

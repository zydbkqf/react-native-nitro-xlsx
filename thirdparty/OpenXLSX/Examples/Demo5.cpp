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

#ifdef _MSC_VER    // conditionally enable MSVC specific pragmas to avoid other compilers warning about unknown pragmas
#   pragma warning(push)
#   pragma warning(disable : 4244)
#endif // _MSC_VER

#include <OpenXLSX.hpp>
#include <chrono>
#include <iostream>
#include <numeric>
#include <random>

using namespace std;
using namespace OpenXLSX;

int main(int argc, char *argv[])
{
    cout << "********************************************************************************\n";
    cout << "DEMO PROGRAM #05: Ranges and Iterators\n";
    cout << "********************************************************************************\n";
    cout << "Note: you can test cell XML erasure by providing command line parameter iterator-erase or range-erase\n";
    cout << "      adding parameter full-erase will expand the range to delete to the full worksheet (can be slow)\n";
    cout << "********************************************************************************\n";

    bool testIteratorErase = false;
    bool testRangeErase = false;
    bool fullErase = false;
    for (int argpos = 1; argpos < argc; ++argpos) {
        if (std::string(argv[argpos]) == "iterator-erase") {
            testIteratorErase = true;
    continue;
        }
        if (std::string(argv[argpos]) == "range-erase") {
            testRangeErase = true;
    continue;
        }
        if (std::string(argv[argpos]) == "full-erase") {
            fullErase = true;
    continue;
        }
    }
    if( testIteratorErase )
        cout << "Test for cell XML erasure by iterator is selected" << std::endl;
    if( testRangeErase )
        cout << "Test for cell XML erasure by range is selected" << std::endl;
    if( fullErase ) {
        if( testIteratorErase || testRangeErase )
            cout << "Activating worksheet full erase" << std::endl;
        else
            cout << "Ignoring full-erase switch because no erasure test is selected" << std::endl;
    }

    // With OpenXLSX, a range of cells can be defined, in order to iterate through the
    // cells in the range. A range is a quadratic region of cells in a worksheet.
    // A range can be defined using the 'range()' method on an XLWorksheet object. This function
    // takes two XLCellReferences: the cell in the upper left corner of the range, and the cell
    // in the lower right corner.
    // The resulting XLCellRange objects provides 'begin()' and 'end()' (returning iterators),
    // so that the object can be used in a range-based for-loop.

    // First, create a new document and access the sheet named 'Sheet1'.
    cout << "\nGenerating spreadsheet ..." << endl;
    XLDocument doc;
    doc.create("./Demo05.xlsx", XLForceOverwrite);
    auto wks = doc.workbook().worksheet("Sheet1");

    // Create a random-number generator (to be used later)
    std::random_device                 rand_dev;
    std::mt19937                       generator(rand_dev());
    std::uniform_int_distribution<int> distr(0, 99);

    // Create a cell range using the 'range()' method of the XLWorksheet class.
    // The 'range()' method takes two XLCellReference objects; one for the cell
    // in the upper left corner, and one for the cell in the lower right corner.
    // OpenXLSX defines two constants: MAX_ROWS which is the maximum number of
    // rows in a worksheet, and MAX_COLS which is the maximum number of columns.
    auto rng = wks.range(XLCellReference("A1"), XLCellReference(OpenXLSX::MAX_ROWS, 8));

    // An XLCellRange object provides begin and end iterators, and can be used in
    // range-based for-loops. The next line iterates through all the cells in the
    // range and assigns a random number to each cell:
    for (auto& cell : rng) cell.value() = distr(generator);

    // Saving a large spreadsheet can take a while...
    cout << "Saving spreadsheet ..." << endl;
    doc.save();
    doc.close();

    // Reopen the spreadsheet..
    cout << "Re-opening spreadsheet ..." << endl;
    doc.open("./Demo05.xlsx");
    wks = doc.workbook().worksheet("Sheet1");

    // Create the range, count the cells in the range, and sum the numbers assigned
    // to the cells in the range.
    cout << "Reading data from spreadsheet ..." << endl;
    rng = wks.range(XLCellReference("A1"), XLCellReference(OpenXLSX::MAX_ROWS, 8));
    cout << "Cell count: " << std::distance(rng.begin(), rng.end()) << endl;
    cout << "Sum of cell values: "
         << accumulate(rng.begin(), rng.end(), 0, [](uint64_t a, XLCell& b) { return a + b.value().get<int64_t>(); });
    cout << endl;

    // Cell erase by iterator: slower, but allows to erase individual cell's XML directly - will not erase empty row XML
    if (testIteratorErase) {
        std::string firstCellRef = fullErase ? "A1" : "A6";
        uint32_t lastRow = fullErase ? OpenXLSX::MAX_ROWS : 10000;
        uint16_t lastCol = 8;
        auto rangeToErase = wks.range(XLCellReference(firstCellRef), XLCellReference(lastRow, lastCol));
        cout << "deleting range " << rangeToErase.address() << std::endl;
        uint64_t eraseCount = 0;
        uint64_t millisBefore = std::chrono::duration_cast< std::chrono::milliseconds >( std::chrono::steady_clock::now().time_since_epoch() ).count();
        for (auto it = rangeToErase.begin(); it != rangeToErase.end(); ++it) {
            if (it.eraseCell())
                ++eraseCount;
        }
        uint64_t millisElapsed = std::chrono::duration_cast< std::chrono::milliseconds >( std::chrono::steady_clock::now().time_since_epoch() ).count() - millisBefore;
        cout << "deleted " << eraseCount << " cells in range " << rangeToErase.address() << " in " << millisElapsed << " milliseconds" << std::endl;
    }

    // Cell erase by range: fast, allows to erase large ranges and will also erase row XML for rows that end up empty
    if (testRangeErase) {
        std::string firstCellRef = fullErase ? "A1" : "A1";
        uint32_t lastRow = fullErase ? OpenXLSX::MAX_ROWS : 9995;
        uint16_t lastCol = 8;
        auto rangeToErase = wks.range(XLCellReference(firstCellRef), XLCellReference(lastRow, lastCol));
        cout << "deleting range " << rangeToErase.address() << std::endl;
        uint64_t millisBefore = std::chrono::duration_cast< std::chrono::milliseconds >( std::chrono::steady_clock::now().time_since_epoch() ).count();
        uint64_t eraseCount = rangeToErase.eraseRange();
        uint64_t millisElapsed = std::chrono::duration_cast< std::chrono::milliseconds >( std::chrono::steady_clock::now().time_since_epoch() ).count() - millisBefore;
        cout << "deleted " << eraseCount << " cells in range " << rangeToErase.address() << " in " << millisElapsed << " milliseconds" << std::endl;
    }
    if (testIteratorErase || testRangeErase)    // for either test, perform an additional document save for the modifications
        doc.save();

    doc.close();

    return 0;
}

#ifdef _MSC_VER    // conditionally enable MSVC specific pragmas to avoid other compilers warning about unknown pragmas
#   pragma warning(pop)
#endif // _MSC_VER

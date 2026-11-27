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

#include <OpenXLSX.hpp>
#include <iostream>

using namespace std;
using namespace OpenXLSX;

int main()
{
    cout << "********************************************************************************\n";
    cout << "DEMO PROGRAM #02: Formulas\n";
    cout << "********************************************************************************\n";

    XLDocument doc;
    doc.create("./Demo02.xlsx", XLForceOverwrite);
    auto wks = doc.workbook().worksheet("Sheet1");

    // Similar cell values, which are represented by XLCellValue objects, formulas are represented
    // by XLFormula objects. They can be accessed through the XLCell interface using the .formula()
    // member function. It should be noted, however, that the functionality of XLFormula is somewhat
    // limited. Excel often uses 'shared' formulas, where the same formula is applied to several
    // cells. XLFormula cannot handle shared formulas. Also, it cannot handle array formulas. This,
    // in effect, means that XLFormula is not very useful for reading formulas from existing spread-
    // sheets, but should rather be used to add or overwrite formulas to spreadsheets.

    wks.cell("A1").value() = "Number:";
    wks.cell("B1").value() = 1;
    wks.cell("C1").value() = 2;
    wks.cell("D1").value() = 3;

    // Formulas can be added to a cell using the .formula() method on an XLCell object. The formula can
    // be added by creating a separate XLFormula object, or (as shown below) by assigning a string
    // holding the formula;
    // Nota that OpenXLSX does not calculate the results of a formula. If you add a formula
    // to a spreadsheet using OpenXLSX, you have to open the spreadsheet in the Excel application
    // in order to see the results of the calculation.
    wks.cell("A2").value() = "Calculation:";
    wks.cell("B2").formula() = "SQRT(B1)";
    wks.cell("C2").formula() = "EXP(C1)";
    wks.cell("D2").formula() = "LN(D1)";

    // The XLFormula object can be retrieved using the .formula() member function.
    // The XLFormula .get() method can be used to get the formula string.
    XLFormula B2 = wks.cell("B2").formula();
    XLFormula C2 = wks.cell("C2").formula();
    XLFormula D2 = wks.cell("D2").formula();

    cout << "Formula in B2: " << B2.get() << endl;
    cout << "Formula in C2: " << C2.get() << endl;
    cout << "Formula in D2: " << D2.get() << endl << endl;

    // Alternatively, the XLFormula object can be implicitly converted to a string object.
    std::string B2string = wks.cell("B2").formula();
    std::string C2string = wks.cell("C2").formula();
    std::string D2string = wks.cell("D2").formula();

    cout << "Formula in B2: " << B2string << endl;
    cout << "Formula in C2: " << C2string << endl;
    cout << "Formula in D2: " << D2string << endl << endl;

    doc.save();
    doc.close();

    return 0;
}

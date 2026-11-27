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

#ifdef ENABLE_NOWIDE
    #include <nowide/iostream.hpp>
    namespace boost {}        // ensure that namespace exists, even if boost doesn't define it
    using namespace boost;    // depending on library version, nowide namespace is hidden in boost::nowide
    using nowide::cout;
#else
    #include <iostream>
    using std::cout;
#endif

bool nowide_status()
{
#ifdef ENABLE_NOWIDE
    return true;
#else
    return false;
#endif
}

using namespace OpenXLSX;

int main()
{
    cout << "********************************************************************************\n";
    cout << "DEMO PROGRAM #04: Unicode\n";
    cout << "********************************************************************************\n";
    cout << "nowide is " << ( nowide_status() ? "enabled" : "disabled" ) << "\n";

    // Unicode can be a real pain in the neck. While UTF-8 encoding has become the de facto standard
    // encoding on Linux, macOS and the internet, some systems use other encodings, most notably
    // Windows which use UTF-16.
    // OpenXLSX is based on UTF-8. That means that all text input and output MUST be in UTF-8 format.
    // On Linux and MacOS, this will work out of the box because UTF-8 is baked into those systems.
    // On Windows, on the other hand, input and output must be converted to UTF-8 first. This includes
    // input strings that are hard-coded into your program. To stay sane, it is recommended that
    // all your source code files are in UTF-8 encoding. All major compilers and IDEs on windows
    // support UTF-8 encoded source files.
    // To convert input/output manually, you can use the Windows API, or 3rd party libraries, such
    // as Boost.NoWide.
    // In this example Boost.NoWide is used, as it provides some handy functionality that enables
    // console input/output with implicit conversion to/from UTF-8 on Windows.

    // First, create a new document and access the sheet named 'Sheet1'.
    // Then rename the worksheet to 'Простыня'.
    XLDocument doc1;
    doc1.create("./Demo04.xlsx", XLForceOverwrite);
    auto wks1 = doc1.workbook().worksheet("Sheet1");
    wks1.setName("Простыня");

    // Cell values can be set to any Unicode string using the normal value assignment methods.
    wks1.cell(XLCellReference("A1")).value() = "안녕하세요 세계!";
    wks1.cell(XLCellReference("A2")).value() = "你好，世界!";
    wks1.cell(XLCellReference("A3")).value() = "こんにちは 世界";
    wks1.cell(XLCellReference("A4")).value() = "नमस्ते दुनिया!";
    wks1.cell(XLCellReference("A5")).value() = "Привет, мир!";
    wks1.cell(XLCellReference("A6")).value() = "Γειά σου Κόσμε!";

    // Workbooks can also be saved and loaded with Unicode names
    doc1.save();
    doc1.saveAs("./スプレッドシート.xlsx", XLForceOverwrite);
    doc1.close();

    doc1.open("./スプレッドシート.xlsx");
    wks1 = doc1.workbook().worksheet("Простыня");

    // The nowide::cout object is a drop-in replacement of the std::cout that enables console output of UTF-8, even on Windows.
    cout << "Cell A1 (Korean)  : " << wks1.cell(XLCellReference("A1")).value().get<std::string>() << '\n';
    cout << "Cell A2 (Chinese) : " << wks1.cell(XLCellReference("A2")).value().get<std::string>() << '\n';
    cout << "Cell A3 (Japanese): " << wks1.cell(XLCellReference("A3")).value().get<std::string>() << '\n';
    cout << "Cell A4 (Hindi)   : " << wks1.cell(XLCellReference("A4")).value().get<std::string>() << '\n';
    cout << "Cell A5 (Russian) : " << wks1.cell(XLCellReference("A5")).value().get<std::string>() << '\n';
    cout << "Cell A6 (Greek)   : " << wks1.cell(XLCellReference("A6")).value().get<std::string>() << '\n';


    cout << "\nNOTE: If you are using a Windows terminal, the above output may look like gibberish,\n"
                    "because the Windows terminal does not support UTF-8 at the moment. To view to output,\n"
                    "you can use the overloaded 'cout' in the boost::nowide library (as in this sample program).\n"
                    "This will require a UTF-8 enabled font in the terminal. Lucinda Console supports some\n"
                    "non-ASCII scripts, such as Cyrillic and Greek. NSimSun supports some asian scripts.\n\n";

    doc1.close();

    return 0;
}

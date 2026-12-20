// SPDX-License-Identifier: AGPL-3.0-only
//
// The Chrono C++ library, shared by every Chrono program.
// Copyright (C) 2026 Rob Vandenberg <RobVandenberg64@gmail.com>
//
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU Affero General Public License version 3 as
// published by the Free Software Foundation.
//
// This program is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero
// General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.


#include "qt_arguments.h"

// --- Version ------------------------------------------------------------
// qt_arguments.cpp 3.1.13

// --- Version history ----------------------------------------------------
// v3.1.13: Initial release: the arguments the UI Theme Editor gives Qt

std::vector<char*> qtArguments(int argc, char* argv[])
{
    static char noGrab[] = "-nograb";
    std::vector<char*> arguments(argv, argv + argc);
    arguments.push_back(noGrab);
    arguments.push_back(nullptr);
    return arguments;
}

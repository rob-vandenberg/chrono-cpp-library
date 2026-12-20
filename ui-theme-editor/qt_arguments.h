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


#pragma once

#include <vector>

// --- Version ------------------------------------------------------------
// qt_arguments.h 3.1.13

// --- Version history ----------------------------------------------------
// v3.1.13: Initial release: the arguments the UI Theme Editor gives Qt

// The program's arguments with -nograb added, so no dropdown or menu ever takes the keyboard (README.md), and the
// closing null pointer of an argument list. Give Qt size() - 1 as the count; the program reads its own arguments
// from argv.
std::vector<char*> qtArguments(int argc, char* argv[]);

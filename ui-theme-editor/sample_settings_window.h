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

#include "chrono/sections_window/c_sections_window.h"

class QSettings;

// --- Version ------------------------------------------------------------
// sample_settings_window.h 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: The window is called Preferences (D-079)
// v3.1.13: Initial release: the sample Settings window of the UI Theme Editor

// A Preferences window with every element a Chrono program's Preferences window has, in the colours being edited.
class SampleSettingsWindow : public CSectionsWindow
{
public:
    explicit SampleSettingsWindow(QSettings* settings, QWidget* parent = nullptr);
};

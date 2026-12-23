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

class CSettingsSection;

// --- Version ------------------------------------------------------------
// sample_program_pages.h 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: The window is called Preferences (D-079)
// v5.0.73: Initial release (D-069)

// The library's own pages of a Preferences window, for the sample one: General, Regional Formats and Keyboard Shortcuts. What a person
// sets there lives only as long as the page; nothing is saved, and nothing changes in the editor or on the computer.
CSettingsSection* sampleGeneral();
CSettingsSection* sampleRegionalFormats();
CSettingsSection* sampleKeyboardShortcuts();

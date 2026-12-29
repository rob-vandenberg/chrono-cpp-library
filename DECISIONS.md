# Decisions of Chrono Cpp Library

One short file per decision: `decisions/D-nnn.md`. Each says on its first line who decided it.

1. [D-001](decisions/D-001.md) One copy of the shared code
2. [D-002](decisions/D-002.md) The library is shared through CMake FetchContent
3. [D-003](decisions/D-003.md) The update feature comes from Chrono Viewer
4. [D-004](decisions/D-004.md) Version numbering
5. [D-005](decisions/D-005.md) README.md is the complete conversion guide
6. [D-006](decisions/D-006.md) Localization is renamed Regional Formats
7. [D-007](decisions/D-007.md) Every library text in all 12 languages
8. [D-008](decisions/D-008.md) List rows scale exactly, rounded down
9. [D-009](decisions/D-009.md) One loop draws every tick mark
10. [D-010](decisions/D-010.md) Theme files say which program saved them
11. [D-011](decisions/D-011.md) The UI theme and the editor theme are separate sub-projects
12. [D-012](decisions/D-012.md) The UI Theme Editor runs through Xwayland on Wayland
13. [D-013](decisions/D-013.md) The colour editor opens 601 px wide
14. [D-014](decisions/D-014.md) No reviewers for the UI Theme Editor work
15. [D-015](decisions/D-015.md) Each colour is a plain colour patch
16. [D-016](decisions/D-016.md) Fully defined colours in base colour groups
17. [D-017](decisions/D-017.md) CMessageBox::discard
18. [D-018](decisions/D-018.md) Selected rows are grey, the focused row is blue
19. [D-019](decisions/D-019.md) We draw everything ourselves
20. [D-020](decisions/D-020.md) A row is a row: row mode or cell mode
21. [D-021](decisions/D-021.md) A Windows twin for the library
22. [D-022](decisions/D-022.md) Six separate backgrounds, and flat menu bar, menus and progress bar
23. [D-023](decisions/D-023.md) Undo, Redo and Reset Defaults in the UI Theme Editor
24. [D-024](decisions/D-024.md) One view of everything a clicked element uses
25. [D-025](decisions/D-025.md) Ctrl+A and Ctrl+Shift+A tick and untick the view shown
26. [D-026](decisions/D-026.md) A disabled button or dropdown has a border of its own
27. [D-027](decisions/D-027.md) The sample message boxes of the UI Theme Editor do not block
28. [D-028](decisions/D-028.md) One click shows all the colours of a row, a tab or a menu bar item
29. [D-029](decisions/D-029.md) The tree of the sample main window is a fixed showcase
30. [D-030](decisions/D-030.md) The UI Theme Editor has its own colour picker
31. [D-031](decisions/D-031.md) A table row in the sample windows is a row
32. [D-032](decisions/D-032.md) The UI Theme Editor names its file and can hide the code names and "follows …"
33. [D-033](decisions/D-033.md) The text of fields and the text of lists have separate colours
34. [D-034](decisions/D-034.md) Flat grey rows, and a list header with its own text and alternate colours
35. [D-035](decisions/D-035.md) The eight states of tick boxes and radio buttons, and the base colour Line, strong
36. [D-036](decisions/D-036.md) A row for every part of a slider, enabled and disabled
37. [D-037](decisions/D-037.md) Text colours for the main menu, and for menus and dropdown lists
38. [D-038](decisions/D-038.md) Help > About in the UI Theme Editor
39. [D-039](decisions/D-039.md) One layout for every section of the colour editor
40. [D-040](decisions/D-040.md) Names without punctuation
41. [D-041](decisions/D-041.md) A colour for the title of a group
42. [D-042](decisions/D-042.md) The colours of a pressed and of a disabled button
43. [D-043](decisions/D-043.md) UI theme files in JSON, and read from XML too
44. [D-044](decisions/D-044.md) Seven shades and three gradients among the base colours
45. [D-045](decisions/D-045.md) The follow colours are chosen in the UI Theme Editor and belong to the theme
46. [D-046](decisions/D-046.md) The UI Theme Editor keeps Hue, Sat and Val
47. [D-047](decisions/D-047.md) A menu bar in the UI Theme Editor, and windows that remember their place
48. [D-048](decisions/D-048.md) Help > About... and F1 in the UI Theme Editor
49. [D-049](decisions/D-049.md) Two buttons for the sample windows in the UI Theme Editor
50. [D-050](decisions/D-050.md) The rows of the UI Theme Editor on two lines
51. [D-051](decisions/D-051.md) "Sample text" before the colours of a row
52. [D-052](decisions/D-052.md) Starting the UI Theme Editor never builds it
53. [D-053](decisions/D-053.md) The menus of the sample windows stay open, and show one list of colours
54. [D-054](decisions/D-054.md) The Icon button: nine colours, and symbols as icons
55. [D-055](decisions/D-055.md) The icons switch with the background they stand on
56. [D-056](decisions/D-056.md) The symbols of an Icon button come from Noto Sans
57. [D-057](decisions/D-057.md) The button About box, and the colour of the row names
58. [D-058](decisions/D-058.md) The UI Theme Editor opens the last dark and the last light theme by itself
59. [D-059](decisions/D-059.md) The base colour Success, and a sample Settings window that keeps its width
60. [D-060](decisions/D-060.md) The sample main window keeps its width too
61. [D-061](decisions/D-061.md) A Settings window closed on a page with an open preview panel does not grow
62. [D-062](decisions/D-062.md) The eight shades
63. [D-063](decisions/D-063.md) A number box is one field, and so is an editable dropdown
64. [D-064](decisions/D-064.md) Seven shades, without Prominent
65. [D-065](decisions/D-065.md) A text box of several lines has the background of fields
66. [D-066](decisions/D-066.md) New built-in themes, and how older files are read
67. [D-067](decisions/D-067.md) A text box of several lines has the border of fields
68. [D-068](decisions/D-068.md) The border of the license in the About box
69. [D-069](decisions/D-069.md) The sections of the UI Theme Editor, and a divider in the list of a sections window
70. [D-070](decisions/D-070.md) The dialog box and the dialog window
71. [D-071](decisions/D-071.md) A dialog box for each step of the update
72. [D-072](decisions/D-072.md) Load built-in theme in the UI Theme Editor
73. [D-073](decisions/D-073.md) Our own modal, and two kinds of dialog windows
74. [D-074](decisions/D-074.md) One refusal for every drop, and the sender is told
75. [D-075](decisions/D-075.md) The class of Settings, the width of a dialog box, and the buttons of the title bar
76. [D-076](decisions/D-076.md) Names and places of files
77. [D-077](decisions/D-077.md) No colour of the interface in the code
78. [D-078](decisions/D-078.md) The custom colours of the colour picker are remembered
79. [D-079](decisions/D-079.md) The window is called Preferences
80. [D-080](decisions/D-080.md) A message above the buttons, and icons with a program's own words
81. [D-081](decisions/D-081.md) One "Follow the system" for the short and the long date
82. [D-082](decisions/D-082.md) The theme of an application in the UI Theme Editor
83. [D-083](decisions/D-083.md) The title bar of the UI Theme Editor says what is loaded
84. [D-084](decisions/D-084.md) High contrast and Custom
85. [D-085](decisions/D-085.md) One import and one export
86. [D-086](decisions/D-086.md) Preview in the import
87. [D-087](decisions/D-087.md) Activate theme after import
88. [D-088](decisions/D-088.md) Moving stripes in a busy progress bar
89. [D-089](decisions/D-089.md) The import dialog names its file
90. [D-090](decisions/D-090.md) Preferences and Keyboard Shortcuts have a fixed smallest size
91. [D-091](decisions/D-091.md) Shortcut files that come with a program
92. [D-092](decisions/D-092.md) The import dialog names the program that shortcuts are of
93. [D-093](decisions/D-093.md) The windows for files are called "Import from..." and "Export to..."
94. [D-094](decisions/D-094.md) The languages that the user defines are a part of the import and the export
95. [D-095](decisions/D-095.md) A shortcut with Shift and a sign is kept by its key

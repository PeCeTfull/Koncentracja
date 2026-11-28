**** Read Me - English ****

Koncentracja 1.0
Autor: PeCeT_full
Strona WWW: https://www.pecetfull.pl
Copyright (c) by PeCeT_full 2026. Koncentracja is published under The MIT License. For more information, please refer to Licence.txt included with the application.
This product includes CWSDPMI by CW Sandmann licensed under GPL-2.0-or-later. The r7 source distribution can be found at: https://sandmann.dotster.com/cwsdpmi/ or downloaded directly at: https://sandmann.dotster.com/cwsdpmi/csdpmi7s.zip. The licensing information is located inside the CWSDPMI directory.

If there are any problems or doubts, please contact me.

----------------
Game description
----------------

Koncentracja is a simple logic game that involves revealing pairs of the same cards by making the least number of moves. It was written in C and uses Allegro library. The game was created as a submission to the MS-TRES jam (https://itch.io/jam/ms-tres)!

Minimal hardware and system requirements: 

* 90 MHz or faster processor; 

* graphics card supporting 640x480 with 16-bit colour palette mode (min. 1 MB of VRAM); 

* 4 MB of available RAM; 

* 1.2 MB of free disk space available where the game exists; 

* MS-DOS 5.0 or newer, FreeDOS, FreeDOS or an operating system from Windows 9x family; DOSBox emulator recommended for Windows NT and newer; 

* mouse not required but recommended.

------------
How to play?
------------

To launch the application, you need to open the file KONCENTR.EXE.

You can select one of the three difficulty levels: 

* easy (14 cards), 

* medium (28 cards), 

* hard (52 cards).

The game begins with all cards spread face-down. To reveal the card, click the left mouse button on it. Flipping the second card will trigger the check - if both cards are the same then they will disappear from the table, in other case they will be flipped back face-down. Regardless of the result, revealing a pair of cards adds 1 point - the less, the better.

If the mouse is unavailable, you can use the keyboard. After hitting F1, a corresponding hotkey letter will appear on the top left corner of each card.

------------
Game options
------------

The application can be opened with additional flags, e.g. "koncentr /polish /nosound". Available flags: 

* /nosound - excludes sound card support. The game will be running without sound.

* /polish - switches the UI language to Polish right after launch. It can be changed during runtime, as well.

The game also features custom skins. All cards (CARD1.BMP-CARD26.BMP) and their common back (CARDBACK.BMP) can be changed. If one of the files are missing, the suitable default image will be displayed instead. Only Windows Bitmap (BMP) format is supported.

------------
Known issues
------------

After opening the game on Windows 9x, loud and unpleasant crackling noises may occur - this mainly concerns Sound Blaster 16 VIBRA cards. This can be solved by either: 

* Ensuring that there is no application running in the background that might be currently using the sound card.

* Launching the game in MS-DOS Mode without a Windows session behind, e.g. by selecting "Command prompt only" from the Windows boot menu (F8 key) or using the startup disk.

* Adding /nosound flag averting the interraction with the sound card to the "koncentr" command.

-----------
Used assets
-----------

Graphics: 

* Font: PCX render of Wine's "MS Sans Serif" font, original authors: Huw D M Davies & Dmitry Timoshkov, licence: LGPL-2.1-or-later (more information in LICENCE.TXT inside the FONT folder).

* Card fronts: taken from the collection at https://commons.wikimedia.org/wiki/File:English_pattern_playing_cards_deck_PLUS_CC0.svg, original authors: Dmitry Fomin & Loren Osborn, licence: CC0.

* DOGS skin: based on the photos from the albums at https://www.flickr.com/photos/pecet_full/albums/72177720330063337/ & https://www.flickr.com/photos/pecet_full/albums/72177720335057058/, original author: PeCeT_full, licence: CC0.

Sounds: 

* alarm.wav & ding.wav: https://opengameart.org/content/ui-sound-effects-button-clicks-user-feedback-notifications, author: Robin Lamb, licence: CC0.

* playcard.wav: https://opengameart.org/content/card-game-sounds, original author: HaelDB, licence: CC0.

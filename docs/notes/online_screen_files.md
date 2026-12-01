# The online screen files (fe/festatenet*): where the real file boundaries are

The July 17 prototype's file list (src/readme.md) has seven online screen files: festatenetaccount,
festatenetchallenge, festatenetconfig, festatenetcreate, festatenetlobby, festatenetmainmenu and
festatenetmessenger (plus festatenethelp). We have four units: festatenetaccount (0x1A3DC8), festatenetconfig
(0x1ADE88), festatenetcreate (0x1B7E40) and festatenetmainmenu (0x1BFE70). The classes show where the missing
files are, and that two of our boundaries are wrong:

| Class (retail range) | In our unit | Real file (July 17 name) |
|---|---|---|
| cFEStateNetMessenger 0x1A3DC8-0x1A71B0, cFEStateReadMessagePopup 0x1A77A0-0x1A81F0 | start of festatenetaccount | festatenetmessenger |
| cFEStateNet base and the account screens 0x1A8xxx-~0x1ADDD0 | festatenetaccount | festatenetaccount |
| cFEStateChallengePopup 0x1ADDD0-0x1AF688, cFEStateChallengeReceivedPopup 0x1AFE08-0x1B0E10 | crosses the festatenetaccount / festatenetconfig boundary | festatenetchallenge |
| cFEStateChatRoom from 0x1B1F88, net config screens | festatenetconfig | festatenetconfig (chat room placement to confirm) |
| cFEStateLobbyMenu 0x1BCB58-0x1BE720 | inside festatenetcreate | festatenetlobby |
| cFEStateOnlineMainMenu from 0x1BFBB8 | festatenetmainmenu | festatenetmainmenu |

So the link order isn't alphabetical (messenger comes first). To do the split properly:

1. Find each file's exact first and last function. A file's last functions are its static-initialiser
   stubs, func(1 or 0, 0xFFFF); its first is usually its first class's constructor or a vtable-adjacent method.
2. Split each file's .rodata too: a unit's constants are contiguous in .rodata, in the same order as .text.
   Splitting only the code leaves the constants in the wrong unit. Caution: splitting a .rodata range whose jump
   tables splat folds into a neighbouring D_ file didn't link identically for online/sharedloginman (see
   docs/reports); check the generated asm/data files before moving INCLUDE_RODATA lines.
3. Move the INCLUDE_ASM blocks (and their C++) between the .cpp files in address order, and move the class
   declarations into matching headers (festatenetmessenger.h, festatenetchallenge.h, festatenetlobby.h).
4. Full link (scripts/verify_build.sh) plus the lost-match check before landing.

## Done (2026-12-01)

- festatenetmessenger = 0x1A3DC8-0x1A8500 (cFEStateNetMessenger, cFEStateReadMessagePopup, func_001A83D8).
- festatenetchallenge = 0x1ADDD0-0x1B3F78: cFEStateChallengePopup (its ctor was festatenetaccount's last
  function), cFEStateChallengeReceivedPopup, cFEStateOnlineCharacterSelect and cFEStateChatRoom. July 17 places
  the chat room's strings in the challenge file's range (0x1DB958-0x1DBA20, before festatenetconfig's first
  assert at 0x1DDDFC), so the chat room is confirmed there.
- Still to do: festatenetlobby (cFEStateLobbyMenu 0x1BCB58 to cFEStateOnlineMainMenu 0x1BFBB8, including
  cFEStateNetCreateRoomPopup and cFEStateLogin: July 17 has their strings between lobby's assert 0x1E3B94 and
  mainmenu's 0x1E5B00) and festatenetmainmenu's start at 0x1BFBB8. Both need festatenetcreate's .rodata piece
  split as well, since that unit owns its constants through INCLUDE_RODATA.

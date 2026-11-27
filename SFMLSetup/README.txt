GD1P03 - 2D Game Programming
2D Platformer Assignment

Title: GET HUTCH HOME
Made by Christian Jamieson

What it is:
  This is a small platformer made in sfml
  The goal is to grab the bone, avoid the spikes, and get hutch to his kennel with his bone
  There are 5 levels altogether, with complexity growing as levels progress

Movement:
  Movement uses velocity based acceleration instead of instant full speed
  You also get a double jump
  There is a bounce system where consecutive jumps can make the next ground jump a bit stronger
  This is needed to reach some higher platforms!  

Level flow:
  Space or enter starts a level
  After a normal level win, space or enter goes to the next level
  After level 5, pressing R sends you back to the main menu
  If you lose all health, pressing R starts you back at level 1

Controls:
  A / Left Arrow    = move left
  D / Right Arrow   = move right
  W / Space / Up    = jump
  S / Down Arrow    = drop through one-way platforms
  R                 = restart current level and lose 1 health
  Esc               = go back to the main menu
  H                 = toggle the help popup
  F1 or ~           = toggle the debug window

Debug controls:
  1 = toggle invincibility
  2 = add 1 health
  3 = remove 1 health
  4 = increase move speed
  5 = decrease move speed
  6 = increase gravity
  7 = decrease gravity
  8 = increase jump strength
  9 = decrease jump strength
  J = increase ground acceleration
  L = decrease ground acceleration
  N = increase max bounce
  M = decrease max bounce
  Q = decrease background music volume
  E = increase background music volume
  B = toggle bounce on or off
  V = reset velocity
  G = skip level

Level text legend:
  # = solid block
  = = one-way platform
  P = player spawn
  B = bone
  H = steak health pickup (+1 HP)
  D = door
  ^ = spike
  S = switch
  X = barrier
  Y = pressure barrier
  T = pressure plate
  O = push block spawn
  . = empty space

Known rough edges:
  Collision is simple aabb collision, so really low fps can still feel a bit rough
  The debug window is mostly text and hotkeys

Assets:
  Font is default Arial font

  The game still works if sprites or audio is missing due to whatever reason
  It just falls back to plain colours/shapes and no sound

  Apart from the dog and bone which are from itch.io, and background which is from craftpix.net
  all assets are drawn by myself

  There are 7 sound assets in total
  3 were recorded by me and 3 were generated on https://sfxr.me/
  the last one is the background music track
  Background music is an old song of mine I thought fit quite well to a dogs journey home:
  https://www.audiotool.com/track/kaleidoscopic-nflijfwx/

  Sound effects are at a consistent volume, but background music volume can be changed from the debug menu

Credits:
  Dog character used from itch.io:
  https://free-game-assets.itch.io/free-street-animal-pixel-art-asset-pack

  Bone sprite taken from itch.io:
  https://frodoundead.itch.io/skull-bones

  Background image taken from Craftpix.net:
  https://craftpix.net/freebies/free-nature-backgrounds-pixel-art/
  

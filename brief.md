Bachelor of Software Engineering – Game Programming | Assignment Brief
© Media Design School at Strayer | Department of Game Development < # >
GD1P03 – 2D Game Programming
2D Platformer(35%)
2D Platformer Example Project (Watson, 2021)
Component code and name GD1P03 – 2D Game Programming
Assignment name 2D Platformer
Weighting 35%
Submission deadline Week 11
Week issued Week 6
Bachelor of Software Engineering – Game Programming | Assignment Brief
© Media Design School at Strayer | Department of Game Development < # >
Brief Overview
The Objective of this assignment is to create a 2D platformer Game, utilising objectoriented programming techniques and the SFML framework. The game should have a
simple collision system and allow the player to move through the level to complete an
objective. The game must use one main window for play and include an additional window
to allow the player to manipulate in-game variables in real time. Both ‘win’ and ‘lose’ states
must be present. The level must make use of some tile-based elements for both rendering
and asset creation. File loading should be used to populate levels with some content.
Group Size
This project is an individual assignment.
Section 1: Basic features
Player Movement
The player should be able to move horizontally continually, using both the arrow keys and
A/D keys, to support multiple input options. For vertical input, the player must be able to
use the spacebar, W, or the Up Arrow to jump. The ‘S’ key (and the Down arrow) must be
able to be used to allow the player to move downward through specific platforms.
Platform Types
There must be at least two different types of usable platforms present in the game in order
to pass. This should include a default ‘ground’ type of tile that acts as the floor of the level.
Another type of platform (such as moving, or time-limited) must be implemented. These
platforms must allow the player to pass through them by pressing the ‘S’ key to fall through
them, to reach the area below.
Enemies / Obstacles
There must be at two different enemies or obstacles for the player. At least one of these
should damage the player, and one must serve as a barrier to the player completing the
level (such as a door, that the player needs to collect a key for.) Enemies and obstacles do
not necessarily need to be defeatable, but the player must have at least two types of
challenges to prevent them from completing the level.
Collision Systems
A collision system must be present, preventing the player from falling through the world,
and must trigger interactions when the player overlaps with an enemy or obstacle,
activating damage or causing the player to restart the level.
Debug Window
Create a second window, that opens at runtime when the user presses a specific key (such
as tilde (~), or the Escape key). This debug menu should allow the player to configure
different properties of the game, such as player health, player invulnerability, damage
values, or other properties. These do not need to relate to only the player, and may include
systems that manipulate global variables, such as time.
Bachelor of Software Engineering – Game Programming | Assignment Brief
© Media Design School at Strayer | Department of Game Development < # >
Section 2: Advanced Features.
Feature A: Level loader / Multiple levels
A system is present that can load multiple levels; this system should make use of text files
to load in content for the player to experience. This system should place the player, static
objects (such as the ground, or obstacles) and dynamic objects (such as enemies or
pickups) into the level, in a loop-based structure. This system should standardise the
loading process, so levels are consistently formatted the same way.
Feature B: Interactable Objects
Interactable objects (such as switches, or pressure plates) are present in the level, that
allow the player to interact with other mechanics or objects. These should allow the player
to progress through the level or interact with other mechanics (such as breaking an object
to receive points.) The goal with interactable objects is to create more dynamism within the
game itself.
Feature C: Physics-Based Interactions
Physics-like objects (like the player) are present, and the player can manipulate their
physics-like behaviour to complete the level. This may include pushing objects onto
pressure plates, toggling the physics-like nature of an object (such as inverting gravity
direction) or scaling objects to manipulate size within the play space. These physics-based
interactions should be between the player and other dynamic objects in the scene.
Section 3: Project Technical Requirements
Build Quality
The source code is expected to meet the following requirements:
• Compiling code:
• Code must build as submitted in both Debug and Release modes.
• No warnings or errors present at Warning Level three for all build targets.
• A folder containing an electronic source code must be included with the
submission.
• Visual Studio solution file, project folder / files, and source files are required.
• Required external data, such as INI files or images (if used).
Coding Standards
Source code is expected to be consistent, making use of clear and concise comments, as
well-articulated variable naming conventions. Functions should minimise repetitive code
use where possible, and logic flow should be clear.
Runtime Quality
The application must not have the following issues:
• Memory leaks.
• Bugs.
• Crashes.
Bachelor of Software Engineering – Game Programming | Assignment Brief
© Media Design School at Strayer | Department of Game Development < # >
Interface Features
The game is required to provide an intuitive interface, with the following features:
• Clear instructions are provided in an external readme file.
• Controls are clearly identifiable and intuitive while using the tool.
• Interface design and layout makes effective use of screen space.
Release Build Zip
A release build executable must be zipped and included with the submission. This is
equivalent to the final build of the game, which is ready for release. Ensure that project
settings are set to Release when creating this build.
Section 4: Submission Guidelines
Submission Notes
All files should be placed in a .zip file for submission and submitted via Canvas.
Naming Conventions
Files should follow the naming conventions outlined below:
StudentName_AssessmentName.zip
AssessmentName_Source.zip
Project_Solution.sln, etc.
AssessmentName_Release.zip
AssessmentName.exe, etc.
AssessmentName_Readme.txt
Section 5: Assessment Criteria
Grading criteria is present on the final page(s) of the assignment brief.
Bachelor of Software Engineering – Game Programming | Assignment Brief
© Media Design School at Strayer | Department of Game Development < # >
Subject Area D C B A A+
Basic
Features
(30%)
Basic features
may be missing,
broken, or
incomplete.
Core player movement
features are implemented, as
are collision systems. The
player movement may have
some issues but is generally
reliable. Collisions are
consistent and do not have
issues with moving the player
incorrectly. There is at least
one enemy or obstacle type
present in the level, and the
game can both be lost, and is
completable.
All prior features are implemented.
Additionally, multiple platform
types are implemented, and the
conditional movement discussed in
section 1 is present. Two different
enemies or obstacles are present,
and these challenge the player in
different ways. The debug window
has also been implemented but
may have only a few options or
systems present to manipulate the
rest of the game.
All prior features are
implemented. The debug window
is more developed and contains
more advanced features that
allow the player to manipulate the
rest of the gameplay. Enemy and
obstacle types implemented may
exceed the expected amount and
challenge the player in more
meaningful ways.
All basic features are
implemented at a high level.
Additional core features are
implemented – such as
more complex player
mechanics – that are well
integrated with the
expected features.
Additionally, the core
features implemented are
done so in a way that
consistently interweaves
the object-oriented systems
together and demonstrates
a higher-level
understanding of the
project.
Advanced
Features
(40%)
Advanced
features may be
missing, broken,
or incomplete.
At least one advanced feature
is implemented.
The advanced feature present
is implemented in an objectoriented manner.
The feature is generally clear,
but may have some reliability
issues.
At least two of the advanced
features are implemented.
Each of the advanced features are
relatively well implemented, with
object-oriented practices and some
conscious design present.
Implemented features are also
conscious of the context and make
use of the library effectively to
perform the required tasks.
All three of the advanced features
are implemented.
Each of the advanced features
has been implemented to a high
level, with considerate practice of
programming, and an eye towards
object-oriented design and
development.
Features are considerate of the
limitations of the platform, avoid
duplicate code where possible,
and are clear and
understandable.
Additional features have
been implemented that go
beyond the expectation of
the assignment. Features
that meet this area should
affect multiple overarching
systems within the game –
such as time rewinding, a
level editor, or other
systems – and are not
limited to interacting with
only the player. Systems
that meet the A+ grade
interact with multiple other
systems within the project.
Bachelor of Software Engineering – Game Programming | Assignment Brief
© Media Design School at Strayer | Department of Game Development < # >
Coding Standards
(20%)
Coding
standards are
not followed -
commenting
may be missing,
and overall flow
of the codebase
lacks principles
of ObjectOriented
Programming.
Some commenting is
present, and the codebase
follows some principles of
Object-Oriented
Programming. A simple
class-based structure is in
place that demonstrates a
baseline understanding of
the fundamentals of OOP.
Commenting is present
throughout the submission,
and OOP is followed
throughout. A clear class
structure with well-defined
logical flow is consistent
throughout the codebase.
Commenting is abundant
throughout the submission
and highlights a clear pattern
of thought throughout
development. Included
comments are also useful. The
class structure present in the
submission is well structured
and demonstrates a high level
of understanding of ObjectOriented systems and
programming.
Commenting and class
structure are of a very high
standard and demonstrate a
very clear understanding of
both the usefulness of
commenting and the
strengths of the principles of
Object-Oriented systems and
Programming. These high
coding standards are
consistent throughout the
submission.
Project Solution
(5%)
Included
solution does not
build or has not
been set up
correctly.
Included solution may
require a simple change to
run. Project Solution has a
basic structure.
Submitted Solution builds
correctly, without changes
needing to be made.
Submitted project is well
structured and makes use of
the IDE to organise files in the
project.
Submitted Solution builds
effectively, makes use of the
IDE to organise files, and
demonstrates a clear
understanding of how the files
in the project can be managed
to keep it well structured.
The project solution has no
issues, is well structured, and
demonstrates a very high level
of understanding of how to
structure the project in an
effective way. Folders, files,
and project settings are all
organised as expected.
Project Build (5%)
No build is
included, or the
build is nonfunctional.
The build is provided for
usage. There may be stability
issues with the build (such as
bugs / crashes) but the
majority of the systems are
able to be used. Some files
may be missing from the
build, causing errors in the
project.
There are no stability issues
with the build. There may be
performance issues or design
bugs that prevent tool usage
consistently, but the tool does
not crash. All necessary files
for the project are included.
No stability issues are present
in the build. Project
performance is generally of a
high level, and there are no
issues present in the build that
prevent usage. There may be a
few performance issues.
Project is both stable and
error-free. The required files of
the project are all present. The
paint tool runs well, and has
no performance issues. The
build package is well
structured, making use of
appropriate folders to keep
the structure neat and tidy. 
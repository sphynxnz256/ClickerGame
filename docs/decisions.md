# Decision log

Design decisions for ClickerGame: what was chosen, the alternatives, why, and my own thinking when I gave it. Newest entries go at the bottom.

## SFML 3.1 before the refactor (2026-11-04)
- **Chose:** Upgrade SFML 2.6.2 → 3.1.0 first, as its own PR, then refactor.
- **Instead of:** Refactoring first, or doing both at once.
- **Why:** The upgrade is mechanical and easy to verify against the known-working structure. SFML 3's rules, such as a sprite needing a texture when it's created, shape how classes should be designed, so designing classes before the upgrade would have meant doing it twice.

## Naming style (2026-11-13)
- **Chose:** PascalCase types, camelCase functions/parameters/locals, `m_` + camelCase members, no `this->`.
- **Instead of:** The old tutorial style of snake_case parameters and `this->` everywhere.
- **Why:** One consistent rule. `m_` makes parameter/member name clashes impossible, while `this->` only works if you never forget it. SFML's own source uses `m_`.
- **My thinking:** I don't normally use snake_case in C++. Some came from YouTube tutorials I followed about 4 years ago, and the rest from an earlier AI session during the SFML 3 migration. camelCase everywhere is my own preference. I only used `this->` because I thought it was best practice, so if the `m_` prefix is better, I'd rather use that.

## Architecture: state / content / rules / view / core (2026-11-13)
- **Chose:** Plain-data state as the single source of truth, content as data, rules as plain C++ with no SFML, and views that read state.
- **Instead of:** One file per action (Unity style), full ECS, or a global event bus.
- **Why:** Each piece of data has one owner, so nothing needs syncing by hand. The rules can be read and tested on their own. Grouping by responsibility suits a game with roughly one action. ECS and a global event bus are overkill at this size.
- **My thinking:** I gave up on this project years ago because of tight coupling. A more recent Unity project felt much better designed: each entity had one stats file as its single source of truth, small separate files handled each action, and things announced events, like an enemy taking damage. I wanted a similar idea here, checked against real game-dev best practice. Best practice but minimal, not over-engineered, and no YouTube or beginner-guide shortcuts. In a bigger game I'd expect separate player, enemy and game state files to make more sense than one big file. Once I understood that this design does keep them separate, the recommendation made sense to me.

## Enemies as data (Type Object) (2026-11-13)
- **Chose:** One `Enemy` with `EnemyType` data. The regular enemy is one type with 5 textures picked at random, and the boss is a second type.
- **Instead of:** Separate `Enemy`/`Boss` classes, or inheritance.
- **Why:** With two classes, every change had to be made twice. A new enemy should be new data, not a new class.
- **My thinking:** I used inheritance for the boss and enemy, and changing one or the other got messy. The regular enemy really is one enemy: the different sprites are only for variety, with the same HP and coin drops. I don't plan to change that unless enemies start attacking, which would add a lot of complexity. I'd rather focus on levels and the upgrade system.

## Content in C++, not JSON (2026-11-13)
- **Chose:** Enemy definitions as C++ constants in `content/`.
- **Instead of:** JSON files loaded at startup.
- **Why:** No library is needed and the compiler checks the data. Revisit when levels add a lot of content.
- **My thinking:** The recommendation works for now. We can consider JSON files if the game gets bigger.

## Levels left out of the refactor (2026-11-13)
- **Chose:** No level system during the refactor. Content still moved into data so levels slot in later.
- **Instead of:** Building levels as part of the refactor.
- **Why:** The refactor's test is "plays exactly the same". Levels also need progression decisions that haven't been made yet.
- **My thinking:** In my mind the refactor was always going to be done without levels. Levels will matter long term, so I wanted to check, but I prefer leaving them for later anyway.

## One frame clock (2026-11-13)
- **Chose:** `Game` measures `dt` once per frame as a `float` of seconds and passes it down. No cap on long frames.
- **Instead of:** A clock in each class, or `sf::Time`, or capping `dt`.
- **Why:** Every part of the game agrees on frame time, which removes the "first frame" workarounds. A cap would change behaviour and can be added later on its own.

## Clicks from events (2026-11-13)
- **Chose:** The SFML "mouse button pressed" event, acting on press, routed first-match-wins in the order buttons → coins → enemy. One click buys one upgrade. Retreat only works while it's visible.
- **Instead of:** Polling whether the button is held, with `mouseHeld` flags. Also considered: acting on release, or giving the click to everything under the mouse.
- **Why:** Each click is handled exactly once, in one place. Hold-to-repeat upgrades and the invisible Retreat button were bugs.
- **My thinking:** I suspected `mouseHeld` and the click flags were relics from using an old SFML version. I didn't realise the button bug existed, and I wanted it fixed.

## Texture cache owned by Game (2026-11-13)
- **Chose:** One `TextureCache` owned by `Game` and passed by reference, loading each texture on first request.
- **Instead of:** A global or singleton, or preloading everything.
- **Why:** Dependencies are visible in constructors. A singleton is hidden coupling. Preloading isn't needed at this size.

## One current enemy, boss flag on the type (2026-11-13)
- **Chose:** A single current enemy whose type switches to the boss and back. Boss-ness is `EnemyType::isBoss`. Game phase is `enum class Phase { Fighting, Dying, Escaping }`.
- **Instead of:** Separate enemy and boss objects, and true/false flags.
- **Why:** A flag can disagree with what's on screen. The type can't. One `Phase` can't be in two states at once.

## Big numbers as double (2026-11-13)
- **Chose:** Coins, damage, HP and costs are `double`. On-screen numbers go through `formatNumber()`, which shows whole numbers for now.
- **Instead of:** `int`, or adding K/M/B suffixes now.
- **Why:** An incremental game passes `int`'s limit of ~2.1 billion. Formatting in one place means a suffix style later is a one-function change.
- **My thinking:** I chose whole numbers for now (option A), because my intent is to keep the game looking the same during the refactor.

## Rules as free functions on the smallest state (2026-11-13)
- **Chose:** Free functions in `namespace rules`, each taking only the state it needs, e.g. `clickDamage(const PlayerState&)`. The boss timer lives in `GameState`, with the time limit on the boss's type.
- **Instead of:** Rule classes, or the timer living in `UI`.
- **Why:** Rules have no data of their own. Narrow parameters show what a rule can and can't touch. The UI should display state, not own it.

## Events deferred (2026-11-16)
- **Chose:** Keep `Game::onEnemyKilled()` as a direct call.
- **Instead of:** A `Signal` listener list for "enemy died" and "boss escaped".
- **Why:** Both reactions live in `Game`, so an event adds indirection without removing coupling. Add events when a second, independent system needs to react, such as sound, stats, achievements or level progress.
- **My thinking:** Agreed: leave events for now.

## Views read state every frame; UI split by job (2026-11-16)
- **Chose:** `HudView`, `HpBarView` and `BossCountdownView` read `GameState` each frame and rebuild their text.
- **Instead of:** One `UI` class with setters that `Game` calls, or only updating text when values change.
- **Why:** The screen can't go stale. SFML already skips rebuilding text when the string is unchanged, so the cost is negligible. Each view has one job and one file.
- **My thinking:** I prefer one file per job, if it isn't over-engineering, and the UI file had got quite long. I was worried that updating text every frame was inefficient. Once I understood that SFML doesn't rebuild text that hasn't changed, rebuilding every frame was the simpler choice.

## Animator split into DeathAnimation and SmokeAnimation (2026-11-16)
- **Chose:** Two classes in `view/`. `DeathAnimation::start(sprite)` copies the enemy's sprite and shrinks its own copy. `SmokeAnimation::start(centre)` takes its position when it starts.
- **Instead of:** Keeping a pointer to the live enemy sprite, or positioning the smoke once at startup.
- **Why:** No raw pointer, and the animation can't leave another object's sprite at scale 0. A sprite copy is cheap, because it only refers to its texture. The smoke doesn't need to know about the window, and can appear elsewhere later.
- **My thinking:** Agreed with both recommendations.

## Game owns its parts as plain members; missing font fails fast (2026-11-16)
- **Chose:** `Game` holds the window, enemy view, font and views as plain members built in the constructor's init list, with no destructor. A missing `arial.ttf` throws, and `main` catches it, prints a clear message and exits.
- **Instead of:** `std::unique_ptr` members created in `init` functions, or printing an error and carrying on with a broken font.
- **Why:** The parts always exist and are never replaced, so a pointer adds nothing. Plain members clean themselves up in reverse declaration order (the rule of zero). The game is unplayable without its font, so failing at startup is clearer than blank text.
- **My thinking:** I want it to fail fast so I can fix the bug, not keep working with the font missing.

## First enemy comes from the state (2026-11-16)
- **Chose:** `rules::startingState()` returns a state with the first enemy already spawned. `Game` builds its enemy view from that state's enemy type.
- **Instead of:** Naming `content::regularEnemy` separately for the view and for the state, or making the sprite optional.
- **Why:** One source for the first enemy, so the view and the state can't disagree. It also removes the throwaway second texture pick at startup.
- **My thinking:** Picking a texture twice looked like bad design to me, so I chose to fix it, not leave it as a minor wart.

## Coins collected by mouse-over, after a short delay (2026-11-17)
- **Chose:** Each frame, `updateCoins` moves each coin and collects it if it is collectable and the cursor is over it. A coin becomes collectable a fixed time after it spawns (`m_pickupDelay`, a private `Coin` member set in `initVariables()`), so it can be caught in flight. The mouse position is polled once per frame in `update()`.
- **Instead of:** Collecting on click, `MouseMoved` events, a separate pass over the coins, collecting in the draw loop, a spatial grid, or letting a coin be collected the moment it spawns.
- **Why:** Polling also collects a coin that lands under a still mouse, which events would miss. The coin loop already visits every coin each frame, so the hover check adds no extra pass; a grid wouldn't help while coins move and there are only tens of them. The player holds the mouse on the enemy's centre, which is where coins spawn, so without a delay every coin would be collected instantly. The delay is a named tuning value, not a hard-coded number.
- **My thinking:** I want to catch coins in flight, but not instantly at the spawn point. If the delay can't be made to feel right, drop it and make coins collectable only once landed.

## Coins fly as projectiles with a random launch (2026-11-25)
- **Chose:** Each coin gets a random launch speed (450-650 px/s) and angle (45-135 degrees) and is pulled down by gravity (2200 px/s^2). Its position is a formula of elapsed time: x = startX + vx * t and y = startY + vy * t + 0.5 * g * t^2. It stops on the floor line, and where it lands is a result of the launch.
- **Instead of:** The quadratic Bezier curve to a random landing spot, a Bezier with a corrected control point, per-frame physics that adds velocity each frame, or choosing the landing spot first.
- **Why:** The sideways movement has one direction, so the path can never curve back on itself. The ranges were checked over every whole-number speed and angle with the 800x600 window, the enemy centred and a coin 56 px wide: the farthest landing is 304 px from the centre against 352 px of room, the highest rise is 96 px, and flights last 0.57-0.79 s. Tuned from a first set (350-550 px/s, 30-150 degrees, 1800 px/s^2) after play-testing, to get a higher arc and a slightly quicker flight. Choosing the launch (not the landing spot) gives different arcs for different coins. No clamp is needed, and there is no bounce.
- **My thinking:** Forcing a landing spot might not look good with projectile motion, so I chose to randomise the launch angle and speed instead, with ranges picked so coins never leave the screen or hit its sides. If the window size, the enemy position or the coin size changes, the ranges need rechecking.

## Kills before the boss live on the boss's type (2026-11-27)
- **Chose:** `EnemyType::killsToSpawn` (10 on `content::boss`, 0 on the regular enemy). `rules::finishDeath` reads it from `content::boss`.
- **Instead of:** A file-level `killsPerBoss` constant in `Spawning.cpp`, or a value in `GameState`.
- **Why:** It is data about the boss, so it sits with the boss like `timeLimit` does, and a different boss can have its own number later. It is not state, because it never changes while playing.

## Coins are built in place with emplace_back (2026-11-27)
- **Chose:** `m_coinsVector.emplace_back(...)` in `Game::dropCoins`, passing the `Coin` constructor arguments.
- **Instead of:** Building a temporary `Coin` and copying it in (the old code), or `push_back(Coin(...))`.
- **Why:** `emplace_back` constructs the coin directly inside the vector, so there is exactly one `Coin` and no copy or move. It is the standard C++11 idiom for adding a new element.
- **My thinking:** There should be only one instance of one coin, never several copies of the same coin.

## EnemyTypes.h renamed to EnemyData.h (2026-11-27)
- **Chose:** `content/EnemyData.h` for the enemy objects (`content::regularEnemy`, `content::boss`). `EnemyType.h` keeps the struct definition.
- **Instead of:** Keeping `EnemyTypes.h`, which differs from `EnemyType.h` by one letter.
- **Why:** The two files do different jobs (the shape of an enemy vs the actual enemies), and names that differ by one letter were easy to confuse.
- **My thinking:** I kept mixing the two files up.

## Enemy data: one value per line with field-name comments (2026-11-27)
- **Chose:** In `EnemyData.h`, each value of an `EnemyType` goes on its own line with a `//fieldName` comment. The language stays C++17.
- **Instead of:** C++20 designated initializers (`.hpMax = 250.0`), or assigning the fields by name in a helper function.
- **Why:** The positional values were hard to match to the struct's fields. Designated initializers would make the names checked by the compiler, but they need `CMAKE_CXX_STANDARD` moved from 17 to 20, a project-wide change that is more than this problem needs. The comments are not checked by the compiler, so if the struct's fields are reordered the comments must be updated by hand.
- **My thinking:** Moving the whole project to C++20 was more than I intended to change, so the comments will do.

## Title screen is also the Esc menu; multiple autosaving game slots (2026-11-30)
- **Chose:** One screen, reachable at any time, with Resume (only while a game is loaded, Esc also resumes), Games (a list of a few fixed slots) and Exit. Each slot holds one game and one save file. Saving is automatic: on a timer, when switching games, and on exit (the Exit button and the window X). Picking a slot loads it (an empty slot starts a new game); picking the loaded game just resumes. A slot can be deleted, after a warning and a second confirming click. A save is written to a temporary file and then renamed, so a crash can't corrupt it.
- **Instead of:** A single autosaving game, unlimited named saves, or manual Save and Load buttons.
- **Why:** Several slots allow separate playthroughs and safe experiments, and autosave means the player never has to think about saving. A fixed small number of slots keeps the screen simple. No manual Save button is needed, and a slot list replaces Load.
- **My thinking:** I want something enjoyable and easy to use, and I'm open to either approach. Esc should return to the game too, and a button back to the title screen may come later.
- **Not built yet:** this entry is the design. Only the visual title screen exists so far.
- **Superseded:** The few fixed slots became a list of games, capped at 5 for now (see "A list of games, like Minecraft worlds", 2026-12-04). The pick-a-slot and second-click-delete flow is replaced by "Games screen: select a game, then press a button" (2026-12-04).

## Title screen looks are data; the buttons are what vary (2026-11-30)
- **Chose:** Each look is one `TitleStyle` entry in `content/TitleStyles.h`, drawn by one `TitleScreenView`. All looks share one layout (title on top, a centred vertical list of buttons on a solid colour) and one font (Crimson Text). What varies is the button: corner radius, border, fill, shadow, size, spacing, and its idle, hover, pressed and disabled looks. Text only varies in bold versus regular. All caps was tried and dropped. Disabled Resume is drawn in every look so that state can be judged.
- **Instead of:** One class per look, or varying layouts, fonts and text effects at the same time.
- **Why:** The looks are the same pieces with different values, which matches the enemy data approach. Changing one thing at a time makes the comparison meaningful. Underline, strike-through and glow don't belong on game buttons.
- **My thinking:** I want to compare fonts too, but later. For now one font and only the button look, so I can see what works.
- **Superseded:** Only one look was kept, and its values now live in `TitleScreenView` (see "Look values live in the class that uses them", 2026-12-02). `TitleStyle` and `content/TitleStyles.h` no longer exist.
- **Note:** The colours and other values shared by the menu screens have since moved to `view/MenuTheme` (see "Shared menu look lives in MenuTheme", 2026-12-04).

## Menu buttons fire on release over the same button (2026-11-30)
- **Chose:** The title screen tracks which button a press started on. A button looks pressed only while the mouse is still over it, and it fires only if the mouse is released over the same button.
- **Instead of:** Firing on press, or polling the mouse button once per frame.
- **Why:** It is the usual menu convention (you can slide off a button to cancel), and the pressed look needs to know where the press started. The in-game enemy click still acts on press.
- **Note:** For the menu screens this tracking now lives in `view/ButtonGroup` (see "Menu screens share their button handling through ButtonGroup", 2026-12-04).

## Screen lives in Game, not GameState (2026-11-30)
- **Chose:** `Screen { Title, Playing }` is declared in `core/Game.h` above the class, and the screen itself is a member of `Game`.
- **Instead of:** Putting it in `GameState` next to `Phase`.
- **Why:** The save file will store `GameState`, and which screen is showing is not part of a saved game.
- **For now:** Esc flips between the title screen and the game, and the game is paused while the title screen is showing. This is temporary so the game can still be reached. Whether the real Esc menu pauses the game is still open.
- **Note:** `Screen` now also has `Games`. Saves will hold only coins, damage and upgrade cost, not the whole `GameState` (see "What a save holds", 2026-12-04).

## One title screen look: "Vivid green 85" (2026-11-30)
- **Chose:** The prototype looks were narrowed to one: dark green background, yellow-green buttons (hue about 85 degrees, saturation boosted) with radius 16, no border, a soft 4-layer shadow, a 1 px lift on hover and a 2 px sink when pressed, in regular Crimson Text. It is one constant, `content::titleStyle` in `content/TitleData.h`, with the struct in `content/TitleStyle.h`. The other 18 looks and the on-screen toggle were deleted.
- **Instead of:** Keeping a list of looks with a toggle, or moving the values into `TitleScreenView` members.
- **Why:** One look needs no list or switching code, and settings this look does not use (border, bold buttons, highlight strip) were removed instead of kept as knobs, because prototype code should not stay in the final code. Keeping the values as one data constant matches `EnemyData.h`, and it makes the look easy to tweak or replace later. The data file is named `TitleData.h` so it can't be confused with `TitleStyle.h` (the same one-letter problem as `EnemyTypes.h`).
- **My thinking:** I'm not sure I'll stay with this green for ever, but it is closest to what I had in mind and gives me something to work with.
- **Superseded:** The colours became slate grey (below), and `TitleStyle.h` and `TitleData.h` were deleted (see "Look values live in the class that uses them", 2026-12-02).

## Title screen colours: cool slate grey (2026-12-02)
- **Chose:** A neutral cool slate grey set for the title screen: background (22, 25, 30), buttons (64, 72, 84) with lighter hover and darker pressed, and light grey-blue text. Sizes, shape and shadow are unchanged.
- **Instead of:** The "Vivid green 85" colours, pure grey, or warm stone grey.
- **Why:** A more neutral base that won't need re-colouring as the game grows. A slight blue tint keeps it from looking flat the way pure grey can. All the colours are in `content/TitleData.h`, so changing them again is a one-file edit.
- **My thinking:** I wanted to move to a more neutral colour set. Grey scale was the idea, and cool slate was the option I picked to try.
- **Note:** The colours now live as members in `TitleScreenView` (and `Button` for the buttons), not in `content/TitleData.h`.
- **Note:** The background and title colours have since moved from `TitleScreenView` to `view/MenuTheme` (see "Shared menu look lives in MenuTheme", 2026-12-04).

## Title buttons report an action and Game reacts (2026-12-02)
- **Chose:** `TitleScreenView::handleRelease` returns a small `Action` value (`None` or `Exit` for now). `Game` reads it and acts, so the Exit button calls `m_window.close()`, the same call the window's X button uses. A button only fires if the mouse is released over the same button that was pressed.
- **Instead of:** Giving the view the window (or a callback) so it closes the game itself.
- **Why:** The view stays self-contained and knows nothing about the window, which makes it easy to move when `Game` is split into smaller pieces later. Actions are added to the enum only when a button is wired, so there are no unused values.
- **My thinking:** There is one window, so closing it ends the whole game. Saving on exit is left until saving exists.

## Resume continues the last game; for now the one in memory (2026-12-02)
- **Chose:** Resume is greyed out until a game exists, then returns to it. Games starts the game and marks it in progress, and Esc toggles between the title screen and the game (Esc on the title screen only returns to the game once one is in progress). `Game` owns the "game in progress" fact and passes it to the title view each frame. For now the game is the single one in memory.
- **Instead of:** Resume always enabled, or the view keeping its own copy of the flag.
- **Why:** Resume only makes sense when there is a game to go back to, and one owner for that fact means the screen can't disagree with the game. It also lets the whole cycle (title, game, title, game) work before saving exists.
- **My thinking:** Once there are saved games, Resume should resume whichever game was played last, even after the player exits and starts the game again. Until then it is rigged to the game in memory. The Games button starting the game directly is also temporary, until the slot list exists.
- **Note:** The Games button now opens the Games screen, and New Game there starts the game (see "Games screen: select a game, then press a button", 2026-12-04).

## One button for the whole game (2026-12-02)
- **Chose:** A single `Button` class draws every button in the game (title screen and HUD) with one shared look in `content/ButtonData.h`: colours for idle, hover, pressed and disabled, the shadow colour and layer count, the hover lift and the press sink. Each place that creates a button passes in the things that differ: position, size, label, font, text size, corner radius and shadow size. The title screen uses Crimson Text at larger sizes, and the HUD uses arial at 100x30 with a smaller radius and shadow.
- **Instead of:** Two separate button implementations (the old plain grey HUD `Button` and the title screen drawing its own), a shadow and radius that are fixed in the shared look, or radius and shadow scaling automatically from the button height.
- **Why:** All buttons look and animate the same, and there is one place to change the look. Radius and shadow are passed in so a small button can have a smaller radius and shadow than a big one, chosen where the button is made. `RoundedRectangleShape` stays a separate class: it is a drawing piece `Button` uses, like the old `Button` used a rectangle shape.
- **My thinking:** I wanted my buttons all to look the same, and the only differences should be font and size. I never liked the old HUD buttons, and I really like how the title screen buttons work.
- **Note:** The shared look is now private members of `Button` rather than `content/ButtonData.h` (see "Look values live in the class that uses them", 2026-12-02).

## Upgrade button greys out when unaffordable; pressed look from held mouse (2026-12-02)
- **Chose:** The Upgrade button is drawn with the disabled look when the player cannot afford the upgrade, using one rule, `rules::canBuyDamageUpgrade`, shared with the purchase. The hover cost text still shows. HUD buttons get the pressed look while the left mouse button is held over them: `Game` polls the held state once per frame next to the mouse position (only while the window has focus) and passes it to the HUD.
- **Instead of:** Leaving the button looking the same whether or not you can afford it, or tracking presses with events for the HUD.
- **Why:** The greyed-out button tells the player at a glance whether they have enough coins. The held state is only for the look; game clicks still act on press from events, as decided earlier. Sharing one rule means the button and the purchase cannot disagree.
- **My thinking:** The disabled look is a great signal to the player about whether they can afford the upgrade.
- **Also:** The button remembers that a press started on it and keeps the pressed look until release, even if the purchase has just disabled it, so a click always looks like a press and release, and dragging onto a button with the mouse held no longer makes it look pressed.
- **Also:** The disabled fill is a muted grey that is not darker than the pressed fill, so a disabled button does not look pushed in.
- **Also:** The Retreat button stays drawn for a short fixed time after the mouse is released (`m_retreatSettleTime` in `HudView`, counted down with the frame `dt`), so it visibly pops back up before it is hidden.
- **Also:** A new press on the Retreat button is ignored during its short pause, so clicking repeatedly cannot keep an already-used button animating.

## Look values live in the class that uses them; no single-use structs (2026-12-02)
- **Chose:** The button look moved into `Button` as private members set in `initVariables()`, and the title screen look into `TitleScreenView` the same way. `ButtonStyle.h`, `ButtonData.h`, `TitleStyle.h` and `TitleData.h` were deleted.
- **Instead of:** A style struct plus a data constant in `content/` (the `EnemyData` pattern).
- **Why:** Each look had exactly one user, so the struct and its data file added two files and an include chain for no benefit. That pattern fits enemies because several enemy types share one shape. If a second look or a second user ever appears, it can be split out then.
- **My thinking:** We should never make a struct like this if it is only used in one place, and I don't want to assume there will be a use for it later. If we need to split things up later we can, but if there is only one purpose, don't over-engineer for a future that may not happen.
- **Note:** The title screen look that the Games screen shares, including the colours, has since moved to `view/MenuTheme` (see "Shared menu look lives in MenuTheme", 2026-12-04).

## Buttons update once a frame; drawing changes nothing (2026-12-02)
- **Chose:** `Button`, `HudView` and `TitleScreenView` each have an `update` that works out the state (hover, pressed, disabled, what is visible) once per frame, and a `render` that only draws. `Game::update` calls the updates and `Game::render` only the renders.
- **Instead of:** Working out the state inside `render`.
- **Why:** Drawing should not change anything. It also fixes a stale-state edge case: a hidden button (the Retreat button) is still updated every frame, so it never misses the start of a press when it reappears. A shadow with no layers is skipped, so it can never divide by zero.
- **My thinking:** I wanted the render step to only draw, and the divide-by-zero case fixed.

## Menu button on the game screen returns to the title screen (2026-12-03)
- **Chose:** A "Menu" button in the bottom-right corner of the game screen, with the same `Button` look as the others. It fires when the mouse is released over the same button that was pressed. `HudView` records the press and reports the release, and `Game` goes back to the title screen through `openTitleScreen()`, which Esc also uses.
- **Instead of:** Stacking it with Upgrade and Retreat on the left, or firing on press.
- **Why:** It sits apart from the game buttons on the left, and in the bottom-right it does not have to line up with the text and buttons there. In the top-right it looked untidy: lined up with the text it did not work, and lined up with the buttons it left too much space above it. Firing on release lets the press animation finish, like the title screen buttons. Esc still works, but a player should not have to know about it.
- **My thinking:** It is best practice not to assume the player knows to hit Esc. I first thought of bottom right, tried top right, and it did not line up with the left-hand elements, so it is now bottom right.
- **Also:** A press that has started is forgotten when the title screen opens or the window loses focus (`cancelPress()` on the HUD and the title screen), because the release would never arrive and the button would be left half pressed.

## Saves are JSON using nlohmann/json (2026-12-04)
- **Chose:** Save files are JSON, read and written with the nlohmann/json library.
- **Instead of:** A hand-written key=value format, or binary.
- **Why:** It is the industry standard, the files are readable, the library handles parse errors, and it will cope with nested upgrades later.

## What a save holds (2026-12-04)
- **Chose:** Only coins, damage and upgrade cost for now. The cost is saved rather than derived from damage, since another upgrade could change damage. Highest level and upgrades come later. A loaded game starts on a regular enemy with kill count 0, and uncollected coins and boss fights are dropped.
- **Instead of:** Saving the full `GameState`.
- **Why:** These are the only values that need to last between sessions at the moment.
- **My thinking:** All I want to save for now is coins and damage, and later the highest level and upgrades.

## A list of games, like Minecraft worlds (2026-12-04)
- **Chose:** A list of saved games, capped at 5 for now, auto-named game1, game2, and so on. Typing a name is a later addition.
- **Instead of:** A few fixed slots.
- **Why:** Each game is its own thing, like a Minecraft world, and the cap keeps the screen simple while it is tried out.
- **My thinking:** Like Minecraft, where each world is saved. Cap it at 5 and see how it feels. I would like naming eventually.

## Saving plan (2026-12-04)
- **Chose:** Saves go in `ClickerGame\saves\`. A save is written to a temporary file and then renamed, with one backup of the previous save. The game saves on exit (the Exit button and the window X), when switching games (loading another one, or starting a new one while a game is running, saves the running game first), and quietly on a timer, never manually. The save code gets its own `src/save/` module.
- **Instead of:** Saving next to the exe, in LocalAppData or in Saved Games, and a `SaveManager` singleton or save code inside `Game`.
- **Why:** The saves are easy to reach during development, the temporary file and backup protect against a bad write, and a separate module keeps saving apart from the rest of the game (separation of concerns).
- **My thinking:** I want everything easily accessible for development. I like separation of concerns, and I intend to split up `Game.cpp` later.
- **Not built yet:** this entry is the plan.

## Games screen: select a game, then press a button (2026-12-04)
- **Chose:** The Games button always opens the Games screen. Its buttons are New Game, Load, Delete and Back: you select a game, then press a button. Delete asks for confirmation. Back or Esc returns to the title screen. Load, Delete and the list appear when they work. For now the screen shows "No saved games", New Game and Back, and New Game replaces any running game.
- **Instead of:** Clicking a row to load it, with a delete button on each row.
- **Why:** It is the familiar pattern from games like Minecraft, it needs only one Delete button, and it makes accidental loads or deletes less likely. Load, Delete and the list are left out until they work, so there are no dead buttons.
- **My thinking:** The player needs a clear way back, and the screen should copy the title screen's colour theme.

## Shared menu look lives in MenuTheme (2026-12-04)
- **Chose:** What the two menu screens share (fonts, background and title colours, title placement and menu button sizes) lives in `view/MenuTheme`. `Game` owns it and passes it to both menu screens (composition).
- **Instead of:** A base class for the screens (inheritance), copying the values, or one class for both screens.
- **Why:** A second user appeared, which is when "Look values live in the class that uses them" said to split values out. Each screen keeps its own layout, and there is one place to change the shared look.

## Menu screens share their button handling through ButtonGroup (2026-12-04)
- **Chose:** A `view/ButtonGroup` class that each menu screen holds (composition). It owns the screen's buttons, tracks the press, reports which button fired on release, and updates and draws them. Screens keep their labels, layout, which buttons are disabled and what each button means.
- **Instead of:** Duplicating it in each screen, a file of helper functions (each screen would still hold the state and pass it in), or each `Button` reporting its own click (screens would still loop over their buttons).
- **Why:** Two screens already needed identical code and more is coming (Load, Delete, confirmation). `Button` looks after one button, and `ButtonGroup` answers which one was clicked. The HUD buttons behave differently (Upgrade and Retreat act on press, and Retreat has its own timing), so they are left alone.
- **Also:** Each screen defines its buttons once, as a list pairing each button's meaning with its label, so display order and meaning can't get out of step (instead of keeping a separate enum order and label list matched, or `add` returning a number alongside a separate button count).

## Games list layout (planned) (2026-12-04)
- **Chose:** A rounded-corner box about 600 px wide in the centre holding the saved games, with smaller buttons evenly spaced in a horizontal row under it, in the order New Game, Load, Delete, Back (Back far right, on trial).
- **Instead of:** Stacking all the buttons vertically, or Back on its own below the row.
- **Why:** Four stacked buttons take too much height, and the box makes clear it is a list.
- **My thinking:** Stacking Load and Delete too would be a lot of stacked buttons. My vision is smaller horizontal buttons under the list of games, and a rounded box around the saved games to make it clear they are a list. I'll decide later whether Back stays in the row.
- **Not built yet:** it will be built with the games list.

## Deleting the game being played ends it (2026-12-04)
- **Chose:** The player may delete the game they are currently playing. The confirmation must make clear that this ends the game being played. The running game is discarded without saving, and its backup is deleted with it. Resume then loads the most recently played remaining game, or is greyed out if there are none, and Esc on the title screen does nothing until a game is running again.
- **Instead of:** Blocking deletion of the running game, or deleting the file while the game carries on.
- **Why:** It does what the player asked. A running game left in memory would be written back by the next autosave or exit save.
- **My thinking:** Make sure the player knows it will end the game they are playing if they try to delete it.
- **Not built yet:** it will be built with Delete.

## Files include what they use, directly (2026-12-04)
- **Chose:** Each file includes what it uses itself. A `.cpp` does not repeat its own header's includes. Standard and SFML headers stay in `src/stdafx.h`.
- **Instead of:** Relying on other headers to bring things in.
- **Why:** Tidying one header can't break an unrelated file.
- **My thinking:** Relying on other files feels messy.

## SFML Audio and Network removed (2026-12-04)
- **Chose:** Drop both modules from the includes, linking and the SFML build, plus the unused `<memory>` and `<cassert>`.
- **Instead of:** Keeping them for later.
- **Why:** Nothing uses them.
- **My thinking:** I've been thinking about adding sound at some point, but we can add it back when needed. I have no intention of network play.

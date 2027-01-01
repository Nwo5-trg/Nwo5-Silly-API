## v3.6.1
**Fixed**

- ive just been leaking shit omg im so dumb

## v3.6.0
**Added**

- flip object utils

**Removed**

- dumb functions i only ever used (abi breaks are my passion)

**Fixed**

- advanced follow trigger trigger type in triggers.hpp

## v3.5.0
**Added**

- paging utils
- noexcept to small helpers cuz y not

**Changed**

- made query docs a bit clearer

## v3.4.4
**Fixed**

- im dumb

## v3.4.3
**Fixed**

- snapped pos with non 30 grid size

## v3.4.2
**Fixed**

- noop updateeditorbuttons cuz its useless
- some bounding box stuff (abi break but thats fineeee)
- deselect events not working with editor::selection::remove/clear functions

## v3.4.1
**Fixed**

- triggers header whats new

## v3.4.0
**Added**

- font setup function

**Fixed**

- null check
- make vanilla inputs actually look vanilla
- button bg in setup

## v3.3.0
**Added**

- button bg creation functions

**Fixed**
some ui/node.hpp functions

## v3.2.0
**Added**

- a bunch of new utils
- some utils for modifiers/some utils functions in general
- stripped down readme docs a lot but also updated them
- more coltypes
- back objectinsection stuff that i removed for some reason

**Changed**

- reorganized some utils headers and technically some abi breaks but shouldnt fuck up any mods on the index
- as part of that make a lot of small util functions inline so hopefully they can get optimized

**Fixed**

- scaling geode::Buttons

**Removed**

- trigger name constants in favour of object ids absolute added

## v3.1.0
**Added**

- more slider node setup functions
- listen method to SettingCache

**Fixed**

- .string/.text with geode::labels in setup

## v3.0.0
**Added**

- nodes namespace (moved tooltip and sillydrawnode)
- reworked nwo5::settings (now nwo5::cache)
- cached settings automatically load
- cached settings are now memory managed a bit more sanely so now they dont have to strictly be static initialized
- saved value cache
- a bunch of setup functions

**Changed**

- all ui button functions return geode::Button now (and toggler functions return geode::Toggler)
- moved ui::sprite/frame to ui::resources::sprite/frame
- renamed ui::spr/sprFrame to ui::sprite/frame
- use geode object id names instead of my own constants (if that pr actually gets merged :pray:)
- made ui utils all inline so they can mayb get optimized
- m_impl nodes

**Removed**

- deprecated obj functions
- dumb edit button api \<\/3
- some ui syntax functions which were js unnecessary verbosity
- saved settings, setting categories, and settings manager

**Fixed**

- selection get ccarray specialization
- collision blocks in trigger header

**Internal**

- rewrote setup (ide autocomplete should work better and also just scrolling thru the header is a bit more reasonable)
- changed all parameters to be in camelCase
- reorganized utils and ui namespaces

## v2.2.3
**Added**

- more setup functions whats new

**Fixed**

- ui::input

## v2.2.2
**Fixed**

- can select layer
- a crash in layer locked ???

## v2.2.1
**Fixed**

- editor utils prolly
- tooltip getmaxwidth
- drawnode drawellipse/circle thickness

## v2.2.0
**Added**

- more editor utils

**Fixed**

- some editor util crashes
- some group stuff (might replace later idk)

## v2.1.1
**Fixed**

- tooltipinfo create function and made documentation a bit clearer

## v2.1.0
**Added**

- rebranded a bit
- better area trigger support
- node utils

**Fixed**

- i dont even remember lol

## v2.0.1
**Fixed**

- easing again
- more stuff but like fuck documenting right

## v2.0.0
**Added**

- a couple editor events
- renamed a couple Setup functions
- make all ui/node functions return setup
- reworked a couple ui/node functions
- some more ui/node functions
- more color utils
- make ui functions use geode::Label
- make nwo5::utils have alias misc in prelude instead of nutils
- deprecated a few ui functions
- reworked getchildquery (now nwo5::utils::Query)
- more docs

**Fixed**

- make tooltips not break words by default
- typo in gensettings
- made saved setting events final
- easing
- smth smth function call ambiguous (fuck you ?????)

**Internal**

- update todo list and make it appear on repo

## v1.12.0
**Added**

- for each obj
- priority param to setupkeybind
- a few new textures

**Fixed**

- make group labels properly update with trigger functions
- tooltip anchor
- some editor::triggers functions

## v1.11.0
**Added**

- tooltips ! (in ui namespace)
- a bunch more setup functions
- a couple ui layout utils
- *some* geode label support (full support coming in v2 cuz i cant make breaking changes)
- texture constants namespace(s) in ui
- include feature list in metadata

**Fixed**

- make ui layout functions not disable autoscale
- some setup layout functions

## v1.10.5
**Fixed**

- more setup fixes whats new

## v1.10.4
**Fixed**

- settings cache not updating before settings changed listener for some mods
- some other editor things i forgot
- something

**Removed**

- tinker options

## v1.10.3
**Fixed**

- some editor functions (ty ninkaz)

## v1.10.2
**Fixed**

- even dumber sillydrawnode crash

## v1.10.1
**Fixed**

- that or im stupid

## v1.10.0
**Added**

- easier time making layout with ui
- some color utils
- some misc utils
- fully deprecate old ui system 

**Fixed**

- sillydrawnode crash
- fix editor selection utils omg why were they so broken

## v1.9.1
**Added**

- listener for saved settings using addeventlistener

**Fixed**

- some saved setting listener thing
- setup id string view fr fr

## v1.9.0
**Added**

- allow for setting the callbacks of more stuff with setup
- make ui header include some of geodes ui stuff
- events for saved settings
- little changes to readme

**Fixed**

- allow setup id to take string view

## v1.8.0
**Added**

- editor obj str stuffs
- saved setting tweaks

## v1.7.0
**Added**

- some trigger changes
- dumbass font scaling

**Fixed**

- mirror gd behaviour it grid snapped pos
- numtostring impl to use fmt properly
- make EditorValid true slightly earlier

## v1.6.1
**Fixed**

- editor ui loaded function
- register edit tab button

## v1.6.0
**Added**

- more editor functions as always
- editor scale compat functions
- update editor tab buttons in registeredittabbutton so it can b used post hook
- include ranges header with utils

**Fixed**

- dumb stupid ui bug

## v1.5.1
**Fixed**

- added node ids dependency cuz lowk edit tab buttons depends on it but also kinda works without it
- editor::trigger issues 

## v1.5.0
**Added**

- a couple editor functions
- some documentation for editor funcs

**Fixed**

- fix a silly with get chroma when only including color.hpp
- some changelog typos
- setup id formating overload
- constexpr enum_cast

**Internal**

- added a lil python script for setting cache

## v1.4.1
fucked up the version oops

## v1.4.0
**Added**

- hsv/rgb utils !

**Fixed**

- defaults for ui::menu layout overload for it to make a bit more sense

## v1.3.0
**Added**

- a few more functions to setup
- disable ignore anchor for position for ccmenus/cclayers when setting anchor point with setup
- fixed togglewithcallback for togglers
- some more editor viewport utils
- silly draw node
- more editor initialized function
- editor tab button reload

**Fixed**

- numtostring rounding again
- setting cache again

**Removed**

- deprecated setupnode and some misc utils functions (still usable but will be removed when sillyedit is fully updated)

## v1.2.1
**Added**

- readme ui thing

**Fixed**

- fuck windows (im js stupid)

## v1.2.0
**Added**

- ui namespace (u can still in include old bad setup node stuff in nwo5::utils::setup)
- reorganized namespaces
- color/enum_cast

**Fixed**

- numtostring rounding
- some editor functions not being available in editorui::init
- made span ptrs const

## v1.1.0
**Added** 

- mod specific settings
- a bunch of trigger utils
- make (some) editor functions safer (remind me to do this for more of them)
- templated easing functions and made them copy cocos easing functions
- array utils rework
- renamed category decl macro
- some more editor color utils
- better edit highway robbery
- conditional editor tab button function

**Fixed** 

- editor tab buttons
- update editor updating duration lines
- str count
- editor::selection::get
- category macro

## v1.0.0
- initial release
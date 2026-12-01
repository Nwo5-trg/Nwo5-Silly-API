# Silly API
a bunch of utils for my mods to make my life easier

if ur not a dev this is useless to u

theres a documentation for pretty much everything in headers, otherwise heres some half finished docs that overviews everything !

# cache
## overview
```cpp
#include <nwo5.silly-api/cache/include.hpp>

using namespace nwo5::cache;
```

cache settings and saved values as variables with compile time types :3

## basic usage
first write ur setting in mod.json like normal
```json
{
    "settings": {
        "enabled": {
            "type": "bool",
            "name": "Enabled",
            "default": true
        }
    }
}
```

then make a "settings" header like this
```cpp
// settings.hpp
#include <nwo5.silly-api/cache/include.hpp>

using namespace nwo5::cache;

namespace settings {
    inline SettingCache<bool> enabled{"enabled" /* key */};
}
```

thats it :3

u can use the setting like this now

```cpp
bool init() {
    if (!MenuLayer::init()) {
        return false;
    }

    if (!settings::enabled) {
        return true;
    }

    return true;
}
```

it should pretty much always convert to the right type but if it doesnt (usually for strings) u can call `.get()`

if you need the underlying setting, u can also call `.data()`

## value cache
saved values are pretty much the same thing

```cpp
// values.hpp
#include <nwo5.silly-api/cache/include.hpp>

using namespace nwo5::cache;

namespace values {
    inline ValueCache<int> silliness{"silliness" /* key */, 100 /* optional default */};
}
```

u can also listen to both valuecache and setting cache by calling `.listen()`

# editor
## overview
```cpp
#include <nwo5.silly-api/editor/include.hpp>

using namespace nwo5::editor;
using namespace nwo5::editor::objects;
using namespace nwo5::editor::selection;
using namespace nwo5::editor::constants;
using namespace nwo5::editor::triggers;
```

a bunch of functions to make interacting with the editor a lil easier

## editor
most utils are in the `nwo5::editor` namespace

these include moving the editor camera, toggling controls, interacting with layers, and more :3

the namespace also has a few events u can listen to and a slightly faster typeinfo_cast for triggers (by first checking ids instead of typeinfo)

## objects
a bunch of functions for modifying and interacting with objects

creating objects, moving/rotating/scaling, changing colors, interacting with groups, etc...

after calling functions from here you should prolly call `nwo5::editor::update` to update editor buttons and such

## selection
u can treat this namespace as basically a singleton for editor selection

lets u easily get, add, remove, and clear the editor selection

after calling functions from here you should prolly call `nwo5::editor::update` to update editor buttons and such

## constants
a couple miscellaneous editor constants

## triggers
compile time info about every trigger in the game (this took me so long)

also utils for interacting with triggers like changing target group

# nodes
## overview
```cpp
#include <nwo5.silly-api/nodes/include.hpp>

using namespace nwo5::nodes;
```

some custom nodes, self explanatory

## basic usage
there are only 2 nodes here rn, `tooltip` and `sillydrawnode`

tooltip is, well, take a guess

sillydrawnode is a partial drawnode rewrite to support some more modern cpp and have some more functions and stuff (kinda incomplete)

# ui
## overview
```cpp
#include <nwo5.silly-api/ui/include.hpp>

using namespace nwo5::ui;
using namespace nwo5::ui::resources;
using namespace nwo5::ui::resources::sprite;
using namespace nwo5::ui::resources::frame;
```

a bunch of ui utils (pretty much js tailored to me)

## setup
this is prolly the main feature in the ui header, its a ui builder ripoff :3

the main usage difference is instead of creating nodes by calling a create function, you make them by calling functions in `include/ui/nodes.hpp` (or wrapping a preexisting node in `Setup(ptr)`)

setup offers some different functions but pretty much the same core concept, it was rly js made to make my life easier

## utils
syntax sugar

instead of `ptr->getScaledContentWidth` its `ui::sw(ptr)`

these shorter versions exist for position and size (position also has left, right, up, down, etc... functions)

## textures (resources::sprite/frame)
named constants for a decent chunk of the games resources

made to mayb make finding textures a lil easier

# utils
## overview
```cpp
#include <nwo5.silly-api/utils/include.hpp>

using namespace nwo5::utils;
using namespace nwo5::utils::array;
```

a bunch of general geode/cocos utils

## array
some basic functions for interacting with ccarrays

## color
utils related to colors and a custom hsv class (hsv class is lowk mid and should js b hidden in .cpp icl)

also has a very silly exercise in metaprogramming that allow a single color constant to be convertible to all color types

## easings
all the cceasings but as usable functions

## query
query selector but better, has similar syntax to uibuilder

## misc
a bunch of other random utils for pretty much everything
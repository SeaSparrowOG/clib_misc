# CommonLib Misc
CommonLib Misc is a library that centralizes a few functions I use across several plugins.
## Credits
Heavily inspired, and heavily references [PowerOfThree's CommonLib Utils](https://github.com/powerof3/CLibUtil).
## Requirements
* CommonLibSSE
* CMake
* VCPKG
* Visual Studio 2026
* C++ 23
## Methodology
The functions do not throw errors, and instead use modern `std::expected` and `std::optional` alternatives to simplify control flow. If a function returns a raw pointer, then that pointer is guaranteed to be non-null. Functions that use `std::expected` either return the value requested, or an Error. Errors are classes that have a `ToString()` method for easier printing, and an `IsFatal()` method to denote if I (subjectively) think it is a hard error. 
## PowerOfThree's Tweaks
This library was built with PO3's Tweaks in mind, but does not require it. If the DLL is present, then it will use its brilliant Editor ID cache for both lookup and printing. Form types whose EditorID is natively cached (like Globals) do not require PO3's Tweaks.
## Terminology
* **Formatted String**\
A formatted string is a representation of a form. Can be either the EditorID, or the local formID and the plugin of origin. Examples: `Coolmod.esp|0x800`, `0x800|UncoolMod.esl`, `MagicDamageFire`.
## Functions
### Forms
* `split_formatted_string`\
Parses the components of a formatted string, and returns them as a struct.
* `form_from_string`\
Retrieves the form the string represents.
* `pretty_print`\
Prints detailed information for the form, including EditorID, plugins, name, and local FormID.
### Strings
* `ascii_chr_to_lower`
* `ascii_str_to_lower`
* `ascii_strings_caseless_match`
* `to_num`\
Non-throwing alternative to ClibUtil's `to_num` function.
## Usage
### CMake Port
1. Create `vcpkg.json` and `portfile.cmake` in `cmake/ports/clib_misc`.
1. Edit your `CMakeLists.txt`.
1. Edit your `vcpkg.json`.
```
<Project Root>/
└── cmake/
    └── ports/
        └── clib_misc/
            ├── portfile.cmake
            └── vcpkg.json
```
`portfile.cmake`:
```cmake
vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO SeaSparrowOG/clib_misc
    REF d240db28cd6f63dfb8e5e894b304922e37cec8a0d81adfc99b9f20176b37cb2d
    SHA512 053f4e7c47046cd258d8b8d9d87c5079390c782363bfff7d92302c0c019c73cedd67fb2069cebff89f4412b5f793477dd7024906d618d094cd4f769d344dc085
    HEAD_REF main
)

set(CLIB_MISC_SOURCE	${SOURCE_PATH}/include/clib_misc)
file(INSTALL ${CLIB_MISC_SOURCE} DESTINATION ${CURRENT_PACKAGES_DIR}/include)

vcpkg_install_copyright(FILE_LIST "${SOURCE_PATH}/LICENSE")
```

`vcpkg.json`:
```json
{
  "name": "clib-misc",
  "version-string": "1.0.0",
  "port-version": 1,
  "description": "",
  "homepage": "https://github.com/SeaSparrowOG/clib_misc"
}
```
`CMakeLists.txt`:
```cmake
find_path(CLIB_MISC_INCLUDE_DIRS "clib_misc/clib_misc.hpp")

target_include_directories(
	${PROJECT_NAME}
	PRIVATE
		${CLIB_MISC_INCLUDE_DIRS}
)
```
Project's `vcpkg.json`:
```json
{
  "name": "plugin",
  "version-string": "1.0.0",
  "description": "",
  "homepage": "",
  "license": "GPL-3.0-or-later",
  "dependencies": [
    "clib-misc"
  ],
  "builtin-baseline": ""
}
```

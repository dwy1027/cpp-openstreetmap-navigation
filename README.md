# cpp-openstreetmap-navigation

C++ Windows DLL that reads an OpenStreetMap XML file, extracts named restaurants and shops as points of interest, and extracts highway ways as polylines. A separate map viewer (not included) is expected to load the DLL and draw those features.

## English summary

This repository holds selected source and Visual Studio project files from a UAB coursework assignment (LP OSM, 2022–23). The DLL parses OSM XML with Xerces-C++, stores restaurants, shops, and highway ways, and exposes C exports for a Windows viewer. Shortest-path routing is declared but not implemented. The original solution, viewer, sample maps, and Xerces-C++ binaries are not bundled, and a full build has not been verified in this repository.

## What it does

- Parses OSM XML (`node`, `way`, tags, and node references) through `XML4OSMUtil` and Xerces-C++.
- Keeps named restaurant nodes (`amenity=restaurant`) and named shop nodes (`shop=*`) as points of interest, with colours based on cuisine, shop type, wheelchair access, and opening hours.
- Keeps ways tagged with `highway` and resolves their node references to latitude/longitude coordinates.
- Computes geographic distance with the Haversine formula in `Util`.
- Exports `loadOSMData`, `renderPois`, `renderWays`, and `shortestPath` for a host viewer.

## Tech

- C++
- Visual Studio project (`LP-OSM-2223-DLL.vcxproj`), toolset v142, Windows 10 SDK
- Xerces-C++ (`xerces-c_3D.lib` in the Debug configurations)
- Windows DLL (`__declspec(dllexport)`)

## Layout

| Path | Role |
| --- | --- |
| `XML4OSMUtil.*` | OSM XML parsing with Xerces-C++ |
| `MapaSolucio.*` | Student map implementation: POIs and highway ways |
| `CamiSolucio.*` | Way/path coordinate storage |
| `PuntDeInteres*.*` | Base POI plus restaurant and shop types |
| `MapaRender.*`, `DLL-Bridge.cpp` | Singleton renderer and DLL exports |
| `Util.*` | Tag parsing, logging, Haversine distance |
| `LP-OSM-2223-DLL.vcxproj` | Visual Studio DLL project |

## Build

Requirements:

- Windows
- Visual Studio 2019 or later with the MSVC v142 toolset and a Windows 10 SDK
- Xerces-C++ headers and libraries

The project file expects:

- Include path: `..\third-party\include` (relative to the project directory)
- Library path: `..\third-party\lib`
- Debug configurations link `xerces-c_3D.lib`; Release configurations link `xerces-c_3.lib`

Those `third-party` folders are not in this repository. Place a Xerces-C++ build there, or update the include/library paths in the `.vcxproj`.

Open `LP-OSM-2223-DLL.vcxproj` in Visual Studio and build Debug or Release for Win32 or x64. The output is a DLL. There is no `.sln` file in this repository.

This tree does not include the course map viewer, sample `.osm` files, or the original multi-project solution. Running the DLL therefore requires a host that calls the exported functions and a local OSM XML file.

A full Visual Studio build has not been verified from this repository.

## Status

Implemented in this tree:

- XML parsing into the course `XmlElement` structure
- Restaurant and shop POI extraction
- Highway way extraction
- Haversine distance helper
- DLL exports for loading a map and returning POIs and ways

Unfinished or missing:

- `shortestPath` in `DLL-Bridge.cpp` is an empty stub. The DLL does not compute routes.
- The map viewer, sample maps, Visual Studio solution, and Xerces-C++ dependency are not included.
- Course scaffolding is present (`DO NOT TOUCH THIS` sections, precompiled headers, DLL entry point). Redistribution of that course material is a separate question from the student implementation files.

## Provenance

Recovered UAB academic coursework, including supplied scaffolding. Individual contributions and redistribution permission for the course files still need confirmation. No license is granted in this repository.

# Purpose

- The GRILLSimBridgeExample project is an demo project for the GRILL SimBridge plugin, showing how to utilize features of the plugin.

## Get Started

- This example project utilizes Unreal Engine 5.8.
- [Clone this repository](# Cloning This Repository)
- Open GRILLSimBridgeExample\GRILLSimBridgeExample.uproject and allow it to build modules.

## Cloning This Repository

This repository includes a submodule that may be updated frequently. If you have cloned this repository with `git clone` you must also run the command `git submodule update --init --recursive` to ensure that the submodule code is cloned. However, you can skip this step by cloning this repository with the command `git clone [URL] --recurse-submodule`

If the submodule has already been added to the project but needs to be updated to the most recent state, run the command `git submodule update --remote --merge`

- _**NOTE:**_ The submodule is separate from the GRILL SimBridge plugin that is on the Unreal Engine marketplace. This project should use the submodule. NOT the plugin on the marketplace.

- _**NOTE:**_ Once the submodule is added (or if updating it to a more recent state) the project may need to be built from source. To do so:
  - [Install Visual Studio](https://dev.epicgames.com/documentation/unreal-engine/setting-up-visual-studio-development-environment-for-cplusplus-projects-in-unreal-engine?lang=en-US) (if not already installed).
  - Once Visual Studio is set up, right click on the `GRILLSimBridgeExample.uproject` file and select "Generate Visual Studio project files".
  - Double click on the resulting `GRILLSimBridgeExample.sln` file to open it.
    - Right click on the `GRILLSimBridgeExample` project in Visual Studio's solution explorer and select "Set as Startup Project"
    - Verify "Development Editor" is set as the Visual Studio Solution Configuration.
    - Verify "Win64" is set as the Visual Studio Solution Platform
    - Click on the 'Build' tab at the top of Visual Studio and select "Build GRILLSimBridgeExample".
  - Once the project is finished building, open the Unreal Engine project.

## Usage

- Before opening the project, create  the file `Game.ini` in the [root folder]/Saved/Config/Windows folder containing the following  

``` { .ini }
[/Game/GameModeBPs/SimBridgeGameState.SimBridgeGameState_C]
WorldTerrainCesiumURL=
WorldTerrainCesiumIonToken=
WorldTerrainCesiumIonAssetID=1
PhotogrammetryCesiumURL=
PhotogrammetryCesiumIonToken=
PhotogrammetryCesiumIonAssetID=354307
```  

- Cesium Ion keys will need to be created and set to be able to utilize Cesium. To do so:
  - Set up a Cesium Ion account
    - Follow the steps under 'Step 4: Connect to Cesium Ion' in the [Cesium's Quickstart Guide](https://cesium.com/learn/unreal/unreal-quickstart/#step-4-connect-to-cesium-ion)
  - Access the created token in your Cesium Ion account and copy the token into the Game.ini file created above into the following entries:
    - WorldTerrainCesiumIonToken
    - PhotogrammetryCesiumIonToken
  - The asset IDs can be changed based on what is needed. Asset IDs can be found on the Cesium Ion webpage under the 'My Assets' tab.

- _**Note:**_ If the URL is set, the Token and AssetID will be ignored

- Once the project is open verify that DIS Enumeration mappings and HLA Handle Mappings exist.
  - Select the SimBridgeGameManager actor in the ExampleLevel and locate the DIS Enumeration Mapping variable under the DIS header and locate the HLA Subscription Mapping under the HLA header.

![SimBridgeGameManager](Resources/ReadMeImages/SimBridgeGameManager.png)

- These mappings can be freely modified through locating them in the Content Browser and opening them up.
  - Add mappings to them as desired.
    - _**NOTE:**_ The actors tied to DIS Enumerations have to implement the DIS Interface supplied by the GRILL SimBridge plugin and also should have a DIS Receive Component attached to them. Implement the DIS Interface functions to return the associated DIS components of the actor. Refer to the _**GRILL SimBridge**_ plugin readme for more information.
    - _**NOTE:**_ The actors tied to HLA Handles have to implement the HLA Interface supplied by the GRILL SimBridge plugin and also should have an HLA Receive Component attached to them. Implement the HLA Interface functions to return the associated HLA components of the actor. Refer to the _**GRILL SimBridge**_ plugin readme for more information.

- _**NOTE:**_ Custom mappings files can be created if desired. To do so, right click in the Content Browser, hover Blueprints, and then select the DIS Enumeration Mapping UAsset or HLA Handle Mappings option. Once created, populate the mappings, and then replace the Enumeration Mapping in the SimBridgeGameManager actor with the new created mapping. Refer to the _**GRILL SimBridge**_ plugin readme for more information.

![MappingFileCreation](Resources/ReadMeImages/MappingFiles.png)

- After DIS Enumeration mappings are created, click on play.

- Click on the 'Options' button on the menu that appears on start.

![OptionsButton](Resources/ReadMeImages/OptionsButton.png)
  
- Change the visuals as desired.
  - Entity Labels: An overhead icon for the DIS Entities showing their marking, distance from user, and altitude (if applicable).
    - Entity labels can be clicked on to show additional information on the entity.
  - Entity Icons: An icon that will appear to represent the entity when the user is a certain distance away.
    - Entity icons are currently all the same, but they could be updated to show MIL STD icons for example.
  - Entity Ribbon Trails: Trails that appear behind the DIS Entities to show the path that they have taken.
    - _**NOTE:**_ These visuals are buggy with Cesium if relocating the origin is enabled.
  - Demonstration Mode: This will cause the camera to switch between entities and slowly rotate around them while playing as a scenario viewer.
  - Demo Camera Switch Seconds: This is the period of seconds in which the camera should switch between entities while in demonstration mode.

![VisualOptions](Resources/ReadMeImages/VisualOptions.png)

- Change the DIS network settings as desired.
  - Exercise ID/Site ID/Application ID: DIS specific settings.
    - _**NOTE:**_ Exercise ID needs to match that of what is being sent on the network in order to handle the received packets.
  - Connect Recv Socket: Whether or not to connect a receive socket.
  - Receive Use Multicast: Whether or not the receive socket being connected will use multicast.
    - _**NOTE:**_ If enabled, the Receive IP Address should be a multicast address.
  - Receive Loopback: Whether or not the receive socket should listen for loopback traffic (i.e. traffic from local machine).
  - Receive IP Address: Address to receive DIS packets on.
    - _**NOTE:**_ A receive IP address of 0.0.0.0 will listen to all DIS packets on the network.
  - Receive Port: The port to receive DIS packets on.
  - Connect Send Socket: Whether or not to connect a send socket.
  - Send Connection Type: The connection type to use for the send socket.
    - Current types supported are Multicast, Broadcast, and Unicast.
  - Send IP Address: The IP address to send DIS packets on.
  - Send Port: The port to send DIS packets on.
  - Send Multicast Ttl: The time to live for multicast packets. Only utilized when Send Connection Type is set to Multicast.
- Click on Connect to connect to the network (opens a UDP socket).
  - _**NOTE: This will only connect DIS. HLA will remain unchanged.**_
- If DIS packets are being sent across the network and DIS mappings have been set, then DIS entities should start appearing in the world once connected.
  - _**NOTE:**_ If custom DIS packets are desired to be sent by the sim, refer to the [Modifying](#modifying) section below.

![DISNetworkingOptions](Resources/ReadMeImages/DISNetworkingOptions.png)

- If any issues are encountered on connection attempts, an error message will appear under the network widget.
  - _**NOTE:**_ The Connect/Disconnect buttons will update based on if any sockets are currently opened.

![SocketConnectionError](Resources/ReadMeImages/SocketConnectionError.png)

- Change the HLA network settings as desired.
  - Federate Name: The name to give to this Federate. Needs to be a unique identifier. If it is not unique, a GUID will be appended to it on attempting to connect to the RTI.
  - Federate Type: The name for the type of Federate this is.
  - Federation Name: The name of the Federation that this Federate should join.
  - FOM Modules: All of the FOMs that this Federate cares about. The RTI reads these files to know what it needs to establish. File paths should be relative to the machine the RTI is running on.
    - _**NOTE: Clicking on the '+' icon will add a new FOM entry. Each entry will have an associated '-' icon to remove them.**_
  - Configuration Name: Name of an RTI-defined configuration to use. May be empty to use the RTI's default.
  - RTI Address: RTI address, in whatever format the RTI expects (ex: "host:port").
  - Additional Settings: RTI-specific additional settings. Format is defined by the RTI implementation.
- Click on Connect to connect to the provided RTI and Federation.
  - _**NOTE: This will only connect HLA. DIS will remain unchanged.**_
- If HLA objects and interactions are being sent through the connected RTI and HLA mappings have been set, then HLA entities should start appearing in the world.
  - _**NOTE:**_ If custom HLA objects and interactions are desired to be sent by the sim, refer to the [Modifying](#modifying) section below.

![HLANetworkingOptions](Resources/ReadMeImages/HLANetworkingOptions.png)

- Once all desired options are set, hit 'Apply & Close'. Then click on 'Start' if haven't already.
  - Different roles can be chosen between including:
    - Viewer: A free flying, stealth viewer. Does not emit DIS packets.
    - Tank: A drivable APC Stryker ground vehicle. Emits DIS packets.
    - Aircraft: A flyable F-16. Emits DIS packets.
      - _**NOTE:**_ The F-16 utilizes JSBSim. It has best performance when operating at 120 FPS.

- Click on the 'Entities' button in the top right hand corner of the screen to see available entities in the world.
  - DIS entities will appear under the "DIS" tab and HLA objects will appear under the "HLA" tab.
  - The labels in the listing can be selected to view the entities at various camera angles.
  - Either double click on an entity to go to direct view or select an entity and change the camera dropdown on the bottom right.
    - _**NOTE:**_ Once the camera dropdown is changed away from 'Free Flying', just clicking on an entity will change the camera view to that entity.
    - The available camera options are:
      - Free Flying: Not attached to an entity. User controlled. See the below [Movement](#movement) section for details on controlling it.
      - Direct View: A fixed direct view out the front of the entity. Moves and rotates with the entity.
      - Orbital View - Local: An orbital view of the entity. Moves and rotates with the entity, but can be further rotated around the entity in an orbital perspective. See the below [Movement](#movement) section for details on controlling it.
      - Orbital View - World: An orbital view of the entity. Moves with the entity, but does not rotate with it. It be rotated around the entity in an orbital perspective. See the below [Movement](#movement) section for details on controlling it.

![InGameMenu](Resources/ReadMeImages/InGameMenu.png)

![DISEntityViewer](Resources/ReadMeImages/DISEntityViewer.png)

![HLAEntityViewer](Resources/ReadMeImages/HLAEntityViewer.png)

![EntityCameraOptions](Resources/ReadMeImages/EntityCameraOptions.png)

## Movement

- Press 'Backspace' once playing to return to menu.

- Free Flying Camera movement:
  - Click & Hold & Drag inside the Viewport to look around.
  - W, A, S, D to move.
  - Scrollwheel to increase/decrease speed.
- Orbital View Camera movement:
  - Click & Hold & Drag inside the Viewport to look around.
- Tank
  - Click & Hold & Drag inside the viewport to look around.
  - W, A, S, D to move
- Aircraft
  - Click & Hold & Drag inside the viewport to look around.
  - W, S to Pitch
  - A, D to Roll
  - J, L to Yaw
  - I, K to Throttle

## Modifying

- Handling of DIS packets is performed by each individual DIS Entity.
  - Open up the 'DISEntity_BPBase' actor located in the '\Game\Actors\DISEntities' folder to view how receiving is being performed.
  - Open up the 'AH64_StaticDISSender', 'F16_DISSender', or 'Stryker_DISSender' actor located in the '\Game\Actors\DISEntities' folder to view how sending is being performed.
  - Additional DIS packet processing is performed by the GRILL SimBridge plugin. Refer to its README for additional details.

![DISEntities](Resources/ReadMeImages/DISEntities.png)

- Handling of UDP connections is performed in the 'SimBridgeGameState' located in the '\Game\GameModeBPs' folder.

![SimBridgeGameState](Resources/ReadMeImages/SimBridgeGameState.png)

- Handling of HLA objects and interactions is also performed by each individual HLA object.
  - Open up the 'HLAObject_BPBase' or 'HLAObject_Human' actor located in the '\Game\Actors\HLAObjects' folder to view how receiving is being performed.
  - Open up the 'F16_StaticHLASender' actor located in the '\Game\Actors\HLAObjects' folder to view how sending is being performed.
  - Open up the 'HLAInteraction_Examples' actor to view how interactions can be received and sent.
  - Additional HLA processing is performed by the GRILL SimBridge plugin. Refer to its README for additional details.

![HLAEntities](Resources/ReadMeImages/HLAEntities.png)

## Troubleshooting

- If no entities are appearing in the game, try the below steps:
  - Look at the 'World Outliner' and check if the Entities show there.
    - If so, try enabling labels if not enabled already to locate them in the world.
  - Look at the 'Output Log' or Log File and see if there are warning messages being printed out from the DISEntityManager. Such as one stating that 'No mapping exists between an actor and the DIS Enumeration of: ...'
    - If so, double check the DIS Enumeration mappings that were setup ealier and verify they were setup appropriately.
  - Look at the 'Output Log' or Log File and see if there are error messages being printed out from the HLAFederateSubsystem. Such as one stating that 'Failed to find object ... in the registry. The object and its attributes were not subscribed to.'
  - Verify DIS packets are being sent on the network. This can be done via Wireshark.
  - Verify HLA packets are being sent on the network. This can be done via Wireshark or through the RTI interface.
  - If working on a standalone network, verify that the Windows Firewall is not discarding the packets.
    - Even if packets are seen in Wireshark, the Windows Firewall may still block the traffic.
    - This can be fixed a few different ways. The below list is not all inclusive:
      - Make the Network Profile 'Private' in Windows
      - Add in needed rules into the Firewall to allow the packets through
      - Disable the Windows Firewall. Should be a last resort.

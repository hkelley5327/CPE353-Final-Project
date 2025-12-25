## Berzerk Overload
This is a 4 player shooting game based off the original single player arcade game Berzerk. 

## Usage
Inside "Main Program": Server.pro and Client.pro files.
- To run a single player game: 
    1. Run the server.pro project inside QtCreator
    2. Host IP is autofilled as well as default port, but both can be configured
    3. Clicked configure to start the server.
    4. Click Start Game to run a single player game locally.
    5. Exit server and game dialogs to close and stop server.

- To run a multiple player game:  
    1. Open both server.pro and client.pro inside QtCreator
    2. Run the server.pro project
    3. Use the autofilled IP and Port
    4. Click configure to start server
    5. Run the client.pro
    6. Enter server IP, port is autofilled
    7. Click connect to join the server
    8. Optionally enter username and/or choose player spirit color
    9. Click "Ready Up" checkbox
    10. From server dialog, click Start Game button only when all connected clients have readed up.
    11. Once game starts, clients must click elsewhere in the client dialog widget in order to press space to shoot, else will toggle ready up.
    12. To exit game, close all dialog boxes for both server and client.

## Authors and acknowledgment
Maggie Coonfare, Hannah Kelley, Logan J Boyett, Arwen G Higginbotham, Rachel Wilbanks

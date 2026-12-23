# Jersey-Mike-s-ESP32-Webserver

  ## 1 - Intro
  * 1.1 - Why
  * 1.2 - Sources
  ## 2 - Setup
  * 2.1 - Materials
  * 2.2 - Configuration 
  ## 3 - Executing
  * 3.1 - Running
  * 3.2 - Troubleshooting
    * 3.21 - Software issues
    * 3.22 - hardware issues
  ## 4 - Final result
  * 4.1 - Conclusion



  ## 1 - Intro
  
    1.1 - Why
    
        At my Jersey Mike's location, we have two types of tickets: subs & chips. The sub tickets are used for sandwich orders, such as calls or 
        hot subs, and the chip tickets are used to restock the chips rack upfront. 

        The problem is that those are the only two types of tickets, not accounting for restocking the soda fridge and desserts up front. Whenever we
        do have to restock the two, we use the backs of subs tickets, making it take longer. To add to this, our chip tickets are also outdated,
        requiring us to do the same for non-listed chips. 
        
        So, as someone with an abundance of spare parts, why not upgrade my Jersey Mike's to improve mine and other coworker's efficiency? This 
        project is aimed at making an accessible "online notepad" for my store that is entirely local and easily modifiable. 

        Benefits:
          * Accessibility
          * Improved efficiency
          * Improved organization 
          * Easy modification
          * Eco-friendliness 
    
    1.2 - Sources 
      1. randomnerdtutorials.com/esp32-web-server-microsd-card/ - this is where I got the idea and base script from.
      2. www.w3schools.com - was very helpful in creating the code for the html page.
      3. www.jerseymikes.com - my project is based on this website.
      4. github.com/BombaKOT/Jersey-Mike-s-Tickets - the directory for my Jersey Mike's webpage resources!
      
  ## 2 - Setup
  
    2.1 Materials
    
      For this project, you will need the following materials:
        * An ESP32 
        * Breadboard
        * SD card
        * SD card module 
        * 3 LED lights, whatever color
        * 3 resistors
        * 9 jumper cables

        You can find these products on online shopping platforms like Amazon, or how RNT suggested go on AliExpress.
    2.2 - Configuration
    
      My particular ESP32 is of NODEMCU-ESP32s (www.espboards.dev/esp32/nodemcu-32s), your pinout may differ depending on the model

![ESP32 Views](./README%20Sources/ESP32Views.png)
![Diagram](./README%20Sources/Diagram.png)

      Use a microcontroller programming platform, such as Arduino, for uploading the C++ code found in the ESP32 Resources folder. I have also
      provided an already made sketch for Arduino in the same folder. IMPORTANT: before uploading the code, make sure to change the 
      network credentials at the top of the script to your wifis name and password so the ESP32 can join.
      
      Prior to adding the SD card, make sure the card is formatted FAT32. Afterward, download the webpage files found in the Jersey Mike's 
      Tickets folder and insert it into the card reader. 
      
  ## 3 - Executing
  
    3.1 - Running
    
      After completing setup, you should be able to run the ESP32 by plugging it into a power source.

     How it works: 
      1. The ESP32 powers on and initializes the lights as an indicator.
      2. It tries to mount and confirm the SD card that had been inserted.
      3. It tries to connect to the wifi with the given credentials.
      4. It tried to launch its MDNS and register a domain name with the router.
      5. It sets its response to a http request to be sending the Index.html.
      6. After the final set of lights, if a user searches up the address,
         http://fancytickets.local, the ESP32 will send out the Index.html file,
         along with the rest of the page resources as your phone translates the 
         links imbedded throughout the code

      It may take a minute, but if the credentials are correct, the ESP32 should be able to join the network and register its DNS so that you 
      can look up the designated address. After a series of light blinks, the board should calm to a single light designated as "MAYBE." 
      Searching up the address (in my case http://fancytickets.local) should change the board's light to green as an indicator beside 
      the page loading on your device. 

https://github.com/user-attachments/assets/83a82e29-bcdc-4be0-bf43-2be07732d697

    3.2 - Troubleshooting

      If you aren't modifying the code, then the lights might help you as the blink codes can reveal the issue at hand.

      G - Good pin 
      M - Maybe pin
      B - Bad pin;

        At the start of the program, the maybe pin should be highlighted by default. If it isn't it may reveal an incomplete circuit or power
        issue. If all the lights are working though, the blinking branch should look something like this:

        
  ![Troubleshooting Branch](./README%20Sources/TroubleshootingBranches.png)

        Case 1 - the SD card fails to boot and the ESP32 is having trouble connecting to the wifi. 
        Case 2 - the SD card fails to boot, connect to wifi, and fails to start the DNS. 
        Case 3 - the SD card fails to boot, but everything else goes through.
        Case 4 - the SD card boots, but there is trouble connecting to the wifi.
        Case 5 - The SD card boots, connects to the wifi, but fails to start the DNS.
        Case 6 - Everything successfully goes through.
        
      3.21 - SOFTWARE ISSUES

          If the hardware is functioning properly, the board may display issues with the code itself. 

            SD Card - the SD card may be flagged for either being unable to mount or improper card attachment. This may result from the card
                      being improperly formatted, or causing an issue to the reader by being unable to be read. Double check the formatting,
                      then the overall functionality of the card, and if the issue isn't apparent afterwards, move on to the physical inspection.

            Wifi - the board may be unable to connect to the wifi for a plethora of reasons. The most common reasons are going to be credentials
                    being incorrect, the wifi source being unresponsive to the connection/rejecting it, the ESP32 wifi unable to start up properly,
                    or a deeper network configuration issue. Check the credentials and network responsiveness, and use a network analyzer like 
                    Wireshark to troubleshoot the network. 

            DNS - the board may be unable to initialize the DNS either because the network is rejecting the request (eg., the address already exists),
                  or the board itself might have an issue with its own DNS. I would test this multiple times, and if the issue persists, I would 
                  try to reach the server directly by requesting the ESP32's ip directly (http://your_ip). Aside from a network configuration
                  issue, this also may result from your browser settings, such as disabling the setting that allows google to discover network
                  devices or turning on safe browsing.   

      3.22 - HARDWARE ISSUES

        In this build, the hardware may show some signs of inactivity.

          LIGHTS - If the lights are not working, then it may indicate that they are either burned out or the circuit is incomplete. Swap them
                   out and see what happens. If they continue acting this way, check your circuit configuration.

          SD CARD - If the card is the only component that doesn't seem to be working, use a serial monitor or similar to troubleshoot the 
                    exact problem using the error messages from the board. The most common problems would be card not being attached, 
                    card being improperly formatted, or the card reader having an issue such as improper power or faulty soldering. 

          ESP32 - If the board isn't doing anything, do the same thing as trouble shooting the SD Card and read the serial monitor messages.
                  It may reveal an issue with configuring the SD card, wifi, or DNS, or a deeper issue with the board.

  # 4 - Final result
  
    4.1 - Conclusion

      I successfully got this running in the store, and the owner actually took an interest in the project! After testing it a handful of times, I
      found that the page helped accelerate the stocking process by about 5-10 minutes depending on the task! My coworkers have shown interest in it
      as well, and I'd consider it a success overall.

![In the Store](./README%20Sources/InTheStore.jpg)

      Even though it worked, my boss had said they're not allowed to run it in the store because of corporate check ins, and my manager had said that
      they'd fire me if I brought it back. Even though that hurt a bit, I understand the place they're coming from, and even though I cannot run the
      server I can still just save the files to my phone. I've learned a a lot about how the ESP32 functions, and also got to reimburse my web-design
      skills, which is a success enough for me.

      
      

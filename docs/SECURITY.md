# Security scope

The local review found no evidence of spyware in the reviewed project code. This is not an exhaustive certification of all dependencies, binary blobs, hardware, supply chain or vulnerabilities.

Current public firmware hardening: no normal-operation LAN web portal; browser update GET/POST routes are intercepted with403 before WiFiManager handlers, without upload callbacks; saved passwords are not prefilled in setup; firmware is installed over USB. Setup is first boot or physical10-second credential reset. It still uses an open local setup AP and HTTP, so provision privately and on trusted equipment.

Expected runtime traffic: adsb.fi aircraft requests for the selected airport; aviationweather.gov METAR pressure reports for altitude correction (no weather display or route lookup); NTP/DNS/DHCP and local discovery as needed. Offline terrain, shoreline and startup artwork are stored in flash. No application code was found uploading Wi-Fi credentials. Credentials reside in device storage; physical flash access can expose them.

Do not commit `.env`, passwords, full-device flash/NVS/coredump backups, serial logs containing network details, or this workspace's private `outputs/` and `work/` folders. `.gitignore` is a guard, not a substitute for reviewing staged files.

The board uses a single app partition. The blocked library upload handlers may remain linked into the binary; they are not made available by the setup routes or normal LAN operation. USB flashing remains the supported update path.

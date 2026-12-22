# YUNZII AL68: VIA + OpenRGB

Compile-tested against yunziikeyboard/qmk_firmware 4401f337. NOT tested on hardware.

## Flash
    sudo pacman -S dfu-util openrgb
Enter the bootloader: hold Esc while plugging in USB, or press the button on the back of the PCB.
    lsusb | grep -i 1eaf        # should show 1eaf:0003
    sudo dfu-util -a 2 -d 1eaf:0003 -R -D yunzii_al68_via.bin
Restore stock: same command with stock_restore.bin.

## Permissions
    sudo cp 70-al68.rules /etc/udev/rules.d/
    sudo udevadm control --reload && sudo udevadm trigger
Then replug.

## VIA
Open https://usevia.app in Chromium, enable the Design tab in Settings, load al68_via.json there.

## OpenRGB (1.0 or newer)
Settings > Manual Devices: add a QMK VialRGB device with VID 414A, PID 304E. Restart/rescan.
Or merge into ~/.config/OpenRGB/OpenRGB.json:
    "QMKVialRGBDevices": {"devices": [{"name": "YUNZII AL68", "usb_vid": "414A", "usb_pid": "304E"}]}
Use the "Direct" mode for per-key colors. Don't run VIA and OpenRGB at the same time.

## Keys added
Fn+Q/W/E Bluetooth 1-3, Fn+R 2.4 GHz, Fn+T back to USB, Fn+Backspace bootloader.

## Rebuild from source
Copy keymaps/via into keyboards/yunzii/al68/keymaps/, then:
    make git-submodule
    make yunzii/al68:via
(needs: sudo pacman -S qmk)

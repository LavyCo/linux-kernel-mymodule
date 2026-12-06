# Device Tree Exercise - Raspberry Pi 5

Added a custom Device Tree node named lavymodel.

Updated the Chapter 4 kernel module to implement
probe and remove callbacks that read and print
the Device Tree properties.

## Properties

- Address cells: 2
- Size cells: 1
- Magic packet: 1

## Testing

Successfully rebuilt the kernel using make linux-rebuild
and tested the module on Raspberry Pi 5 using insmod,
rmmod and dmesg.

Both probe and remove printed the expected values.

## Patch

Apply kernel-patch/mymodule.patch first,
followed by device-tree/device-tree.patch.

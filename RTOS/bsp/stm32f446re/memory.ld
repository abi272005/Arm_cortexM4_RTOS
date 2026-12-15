MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

/* The stack grows DOWN, so it starts at the top of RAM. */
_estack = ORIGIN(RAM) + LENGTH(RAM);

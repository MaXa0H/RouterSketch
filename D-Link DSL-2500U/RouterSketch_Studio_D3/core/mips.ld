ENTRY(_start)
PHDRS { code PT_LOAD FILEHDR PHDRS FLAGS(5); data PT_LOAD FLAGS(6); }
SECTIONS {
  . = 0x00400000 + SIZEOF_HEADERS;
  .text : { *(.text.start) *(.text .text.*) } :code
  .rodata : { *(.rodata .rodata.*) } :code
  . = ALIGN(4);
  .init_array : {
    __init_array_start = .;
    KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*))) KEEP(*(.init_array))
    __init_array_end = .;
  } :code
  . = ALIGN(4096);
  .data : { *(.data .data.* .sdata .sdata.* .got*) } :data
  .bss (NOLOAD) : { *(.bss .bss.* .sbss .sbss.* COMMON) } :data
  /DISCARD/ : { *(.MIPS.abiflags .reginfo .pdr .mdebug* .note* .comment .eh_frame*) }
}

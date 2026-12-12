OUTPUT_ARCH(aarch64)
ENTRY(_start)
   /* Specify the memory areas */
   MEMORY
   {
         RAM (xrw)      : ORIGIN = 0x80000 , LENGTH = 0x8000000 /*128MB which is half memory on smallest memory PI, assumes GPU has other half */
    }

PHDRS
{
	text PT_LOAD FLAGS(5);
	data PT_LOAD FLAGS(6);
}

SECTIONS
{
	/*
	* First and formost we need the .init section, containing the code to 
        	* be run first. We allow room for the ATAGs and stack and conform to 
       	* the bootloader's expectation by putting this code at 0x8000.
	*/
	.init 0x80000 : {
		KEEP(*(.init))
	} > RAM :text

	/* 
	* Next we put the rest of the code.
	*/
	.text : {
		. = ALIGN(4);
		 __text_start__ = .;     	/* Label in case we want address of text section start */
		*(.text .text.*)
		 __text_end__ = .;      	/* Label in case we want address of text section end */
	} > RAM :text

	/* 
	* Next we put the rodata .. C/C++ compilers store preset constants here.
	*/
	.rodata :
    	{
       		. = ALIGN(4);
        		__rodata_start__ = .;	/* Label in case we want address of rodata section start */
        		*(.rodata .rodata.*)
        		__rodata_end__ = .;	/* Label in case we want address of rodata section start */
   	} > RAM :text

	/* 
	* Next we put the data.
	*/
	.data ALIGN(0x1000) : {
		. = ALIGN(4);
		 __data_start__ = .;     	/* Label in case we want address of data section start */
		*(.data .data.*)
		 __data_end__ = .;     	/* Label in case we want address of data section end */
	} > RAM :data

	/* 
	* Next we put the align 16 data.
	*/
	.data1 : {
		. = ALIGN(16);
		 __data1_start__ = .;     	/* Label in case we want address of data section start */
		*(.data1 .data1.*)
		 __data1_end__ = .;     	/* Label in case we want address of data section end */
	} > RAM :data

	/* 
	* Next we put the bss data .. C/C++ compilers produce this.
	*/
	.bss :
    	{
		. = ALIGN(4);
		 __bss_start__ = .;     	/* Label in case we want address of BSS section start */
		*(.bss .bss.*)
 		*(COMMON)
		 __bss_end__ = .;     	/* Label in case we want address of BSS section end */
   	} > RAM :data



	
	.stack_core0 :
    	{
        		. = ALIGN(16);  /* Stack must always be aligned to 8 byte boundary AAPCS64 call standard */
        		__stack_start_core0__ = .;
        		. = . + 512;    /* EL0 stack size */
        		__EL0_stack_core0 = .;
        		. = . + 16384;    /* EL1 stack size */
        		__EL1_stack_core0 = .;
        		. = . + 4096;  /* EL2 stack size (start-up) */
        		__EL2_stack_core0 = .;
        		. = ALIGN(16);
        		__stack_end_core0__ = .;    
    	} > RAM :data

	.stack_core1 :
    	{
        		. = ALIGN(16);  /* Stack must always be aligned to 8 byte boundary AAPCS64 call standard */
        		__stack_start_core1__ = .;
        		. = . + 512;    /* EL0 stack size */
        		__EL0_stack_core1 = .;
        		. = . + 512;    /* EL1 stack size */
        		__EL1_stack_core1 = .;
        		. = . + 4096;  /* EL2 stack size (start-up) */
        		__EL2_stack_core1 = .;
        		. = ALIGN(16);
        		__stack_end_core1__ = .;    
    	} > RAM :data

	.stack_core2 :
    	{
        		. = ALIGN(16);  /* Stack must always be aligned to 8 byte boundary AAPCS call standard */
        		__stack_start_core2__ = .;
        		. = . + 512;    /* EL0 stack size */
        		__EL0_stack_core2 = .;
        		. = . + 512;    /* EL1 stack size */
        		__EL1_stack_core2 = .;
        		. = . + 4096;  /* EL2 stack size (start-up) */
        		__EL2_stack_core2 = .;
        		. = ALIGN(16);
        		__stack_end_core2__ = .;  
    	} > RAM :data

	.stack_core3 :
    	{
        		. = ALIGN(16);  /* Stack must always be aligned to 8 byte boundary AAPCS call standard */
        		__stack_start_core3__ = .;
        		. = . + 512;    /* EL0 stack size */
        		__EL0_stack_core3 = .;
        		. = . + 512;    /* EL1 stack size */
        		__EL1_stack_core3 = .;
        		. = . + 4096;  /* EL2 stack size (start-up) */
       		__EL2_stack_core3 = .;
        		. = ALIGN(16);
        		__stack_end_core3__ = .;  
    	} > RAM :data
        . = ALIGN(0x00001000);
	idmap_dir = .;
	.data.idmapd : {. += (3* (1 << 12));} > RAM :data
	. = ALIGN(0x00001000);
	pg_dir = .;
	.data.pgd : { . += (3 * (1 << 12)); } > RAM :data
	.heap :
    	{
     		. = ALIGN(4);
     		__heap_start__ = .;	/* Label in case we want address of heap section start */
                         . = . + 4096;
    		 _end = .; PROVIDE (end = .); /* Any memory from here is free to use so this is end of code and start of heap */
             . = . + 512;
   	 } > RAM :data

	/*
	* Finally comes everything else. A fun trick here is to put all other 
	* sections into this section, which will be discarded by default.
	*/
	/* DWARF metadata stays in the ELF and out of the flat image. */
	.debug_aranges 0 : { *(.debug_aranges .debug_aranges.*) } :NONE
	.debug_info 0 : { *(.debug_info .debug_info.*) } :NONE
	.debug_abbrev 0 : { *(.debug_abbrev .debug_abbrev.*) } :NONE
	.debug_line 0 : { *(.debug_line .debug_line.*) } :NONE
	.debug_str 0 : { *(.debug_str .debug_str.*) } :NONE
	.debug_line_str 0 : { *(.debug_line_str .debug_line_str.*) } :NONE
	.debug_frame 0 : { *(.debug_frame .debug_frame.*) } :NONE
	.debug_loc 0 : { *(.debug_loc .debug_loc.*) } :NONE
	.debug_loclists 0 : { *(.debug_loclists .debug_loclists.*) } :NONE
	.debug_ranges 0 : { *(.debug_ranges .debug_ranges.*) } :NONE
	.debug_rnglists 0 : { *(.debug_rnglists .debug_rnglists.*) } :NONE

	/DISCARD/ : {
		*(*)
	}
}

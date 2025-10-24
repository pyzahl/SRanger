/*___________________________________________________________________________

	Function headers go here
	
___________________________________________________________________________*/     


/*____________________________________________________________________________
;
;       Fonction : unsigned short _FB_Init()
;
;		Initializes the driver and resets the Flash circuit. It detects the Flash 
;		ROM and returns the memory size in words, or zero is the circuit is not 
;		present. This function must be called at least once before any other 
;		function of the driver is called. This function may be called to 
;		reinitialize the driver.
;
;		Input : no input
;
;		Output : no output
;
;		Return : The size of the ROM in 16-bits words 
;				 (in low part of register A)
;				 
;		DSP mode : ---
;
;		Special requirement : no
;		
;       Created		October 8 2002
;
;		Author		Alex Boudreau
;
;___________________________________________________________________________*/

extern unsigned short _FB_Init();

/*____________________________________________________________________________
;
;       Fonction : unsigned short _FB_SetAddress(ushort FB_WAddress)
;
;		This function waits for all pending writes to complete. Then it resets 
;		the FB_WriteAddress register to the 16-bit value passed in argument.
;		If an address set is attempted outside the possible address range for
;		the board, the MI bit is set in the FB_WriteEraseError status word.
;		The function returns the current FB_WriteEraseError status.
;
;		Input : ushort FB_WAddress : this is the 16-bit address for the next write
;								 (in low part of A register)
;		Output : no output
;
;		Return : The current WriteEraseError (in low part of A register) 
;				
;		DSP mode : ---
;
;		Special requirement : no
;		
;       Created		October 09 2002
;
;		Author		Alex Boudreau
;
;____________________________________________________________________________*/


extern unsigned short _FB_SetAddress(unsigned short FB_WAddress);

/*____________________________________________________________________________
;
;       Fonction : unsigned short _FB_FIFOState(ushort *FB_FIFOCount, 
;												ushort *FB_WAddress)
;
;		This function returns the number of words still in the write FIFO in
;		the FB_FIFOCount argument, and the present value of the FB_WriteAddress 
;		register in the FB_Waddress argument. The function returns the current 
;		FB_WriteEraseError status. Note: A return value of zero for FB_FIFOCount
;		does not mean that all writes are completed. The last write may still be 
;		in progress. To verify that all writes have indeed been completed, the WP 
;		bit in the FB_WriteEraseError status register should be checked.
;
;		Input : ushort * FB_FIFOCount	: This is the pointer to a variable for
;								  FIFOCount output (low part of A register)
;				 ushort* WAddress : This is the pointer to a 16-bit
;								   variable FB_WAddress output (sp(1))
;
;		Output : ushort FB_FIFOCount and ushort FB_WAddress
;
;		Return : The current FB_WriteEraseError (in low part of A register) 
;
;		DSP mode : ---
;
;		Special requirement : no
;		
;       Created		October 09 2002
;
;		Author		Alex Boudreau
;
;____________________________________________________________________________*/

extern unsigned short _FB_FIFOState (unsigned short *FB_FIFOCount,unsigned short *FB_WAddress);

/*____________________________________________________________________________
;
;       Fonction : void _FB_ErrorClear()
;
;		The function clears the current FB_WriteEraseError status register.
;		Also, it resets flash memory
;
;		Input : no input
;
;		Output : no output
;
;		Return : no return
;
;		DSP mode : ---
;
;		Special requirement : no
;		
;       Created		October 10 2002
;
;		Author		Alex Boudreau
;
;____________________________________________________________________________*/


extern void _FB_ErrorClear();

/*____________________________________________________________________________
;
;       Fonction : short _FB_Read(unsigned short FB_RAddress)
;
;		The function returns the word read from the _FB_RAddress address. Note
;		that no check is performed to insure that the read occurs in the section
;		occupied by the Flash ROM in the program space memory map (4000H to FFFFH).
;		If a read is attempted between 0000H and 3FFFH, the function simply returns
;		the contents of the on-chip RAM which is mapped at these addresses in the
;		program space.
;
;		Input : ushort FB_RAdress, this is the 16-bit read address
;				(in low part of A register)
;
;		Output : no output
;
;		Return : The 16-bit word read from FB_RAddress 
;
;		DSP mode : ---
;
;		Special requirement : no
;		
;       Created		October 10 2002
;
;		Author		Alex Boudreau
;
;____________________________________________________________________________*/

extern short _FB_Read(unsigned short FB_RAddress);

/*____________________________________________________________________________
;
;       Fonction : unsigned short _FB_SectorErase(unsigned short FB_WAddress)
;
;		The function waits for all pending writes to complete. Then it checks the
;		sector containing the FB_Waddress address to see if it is already erased.
;		If it is already erased it returns. If not it erases the sector, and then
;		it verifies the erasure.
;
;		If a sector erase is attempted outside the possible address range for the 
;		board, the MI bit is set in the FB_WriteEraseError status register.
;		The function returns the current FB_WriteEraseError status.
;		The function does not return until the erase is completed. It typically 
;		takes 0.7s per sector, but may take up to 15s per sector to complete.
;
;		Input : unsigned short FB_WAddress, this is the 16-bit address inside the
;							 sector	to erase (in low part of A register)
;
;		Output : no output
;
;		Return : The current FB_WriteEraseError (in low part of A register) 
;
;		DSP mode : ---
;
;		Special requirement : no
;		
;       Created		October 10 2002
;
;		Author		Alex Boudreau
;
;____________________________________________________________________________*/

extern unsigned short _FB_SectorErase(unsigned short FB_WAddress);

/*____________________________________________________________________________
;
;       Fonction : unsigned short _FB_EraseAll()
;
;		The function waits for all pending writes to complete. Then it erases all
;		the sectors of all the chips present on the board one by one and verifies
;		the erasure. The erasure proceeds sector by sector, using the 
;		_FB_SectorErase function.
;		The function returns the current FB_WriteEraseError status.
;		The function does not return until the erase is completed. It typically 
;		takes 1.4s to erase the two accessible sectors.
;
;		Input : no input
;
;		Output : no output
;
;		Return : The current FB_WriteEraseError (in low part of A register) 
;
;		DSP mode : ---
;
;		Special requirement : no
;		
;       Created		October 10 2002
;
;		Author		Alex Boudreau
;
;____________________________________________________________________________*/

extern unsigned short _FB_EraseAll();

/*____________________________________________________________________________
;
;       Fonction : unsigned short _FB_WritePrepare(unsigned short FB_WAddress, 
;							unsigned short FB_WSize)
;
;		The function pre-erases all the sectors of the Flash circuit, required to
;		write a segment FB_WSize long, from the FB_WAddress address. It then 
;		initializes the FB_WriteAddress register to the value of FB_WAddress, so
;		that the next call to _FB_Write will effectively write at the beginning of
;		the prepared segment.
;		Because erasure is performed sector by sector only, this function may erase
;		more words that are actually specified. This is the case if FB_Waddress is
;		not an address corresponding to the beginning of a sector, or if 
;		FB_Waddress + FB_WSize -1 is not an address corresponding to the end of a
;		sector.
;		The function waits for all pending writes to complete before starting the 
;		erasure.
;		If during the preparation a sector erase is attempted outside the possible
;		address range for the board, the MI bit is set in the FB_WriteEraseError
;		status word.
;		The function returns the current FB_WriteEraseError status.
;		The function does not return until the erasure is completed. The time is 
;		dependant on the length of the segment to be prepared. It typically takes 
;		0.7s per sector to erase.
;
;		Input : ushort FB_WAddress : this is the starting address of the segment to
;								 prepare (in low part of A register)
;				ushort FB_WSize : 	this is the size of the segment to prepare
;								(SP(7))							
;
;		Output : no output
;
;		Return : The current FB_WriteEraseError (in low part of A register)
;
;		DSP mode : ---
;
;		Special requirement : no
;		
;       Created		October 10 2002
;
;		Author		Alex Boudreau
;
;____________________________________________________________________________*/

extern unsigned short _FB_WritePrepare(unsigned short FB_WAddress, unsigned short FB_WSize);

/*____________________________________________________________________________
;
;       Fonction : unsigned short FB_Write(short Data)
;
;		The function places the value of Data in the write FIFO. It normally 
;		returns without waiting for the write to be completed. The writes are
;		performed under INT1 interrupts. However, if the FIFO is full when the 
;		function is called, the function does wait for a slot to be available in
;		the FIFO, before placing the next value in the FIFO and returning.
;		It typically takes 11ms per word to program, so if the function is called
;		while the FIFO is full, it may not return before 11 ms have elapsed.
;		The requested write begins as soon as the previous writes in the FIFO
;		are completed. The data is written at the current value of FB_WriteAddress.
;		If a write is attempted outside the possible address range for the board,
;		the MI bit is set in the FB_WriteEraseError status word.
;		The function returns the current FB_WriteEraseError status. However, 
;		this error word does not reflect the status of the requested write, 
;		because the function does not wait for this write to actually begin.
;
;		Input : shortt Data : this is the data to place in the FIFO 
;						   (low part of A register)
;
;		Output : no output
;
;		Return : The current FB_WriteEraseError (in low part of A register)
;
;		DSP mode : ---
;
;		Special requirement : no
;		
;       Created		October 10 2002
;
;		Author		Alex Boudreau
;
;____________________________________________________________________________*/

extern unsigned short FB_Write(short Data);


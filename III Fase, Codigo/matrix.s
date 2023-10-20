#
# Tatiana Paramo
# Isabella Rodriguez
# Andres Murillo
#
#   Modulos en ensamblador para la clase Memory en C++
#
#   Compile: g++ -g testMemory.cc Memory.cc matrix.s -o testMemory.out
#

.text

#
# Same names as declared in cc file as extern symbols
# Each name is represented by a label in this assembly code
#
.global init			# Memory::Memory( int row, int col )
.global destroy		    # Memory::~Memory()
.global allset			# Memory:allSet( long value )
.global eleset			# Memory::set( int position, long value )
.global eleget			# Memory:get( int position )
.global posverify			# Memory::verify(int, int)

# ---------------------------------------------------------------------------
init:				        # For class constructor
	shl	$3, %rdi		    # use 64 bits words
	push	%rdi			# malloc need its parameter to be pushed on stack
	xor	%rax, %rax	        # set AX to zero
	call	malloc		    # AX will have a pointer to new allocated space
	pop	%rdi
	ret

# ---------------------------------------------------------------------------
destroy:				    # For class destructor
	push	%rdi
    push	%rsi    # todo rsi es nuevo 
	call	free
	pop	%rdi
    pop	%rsi
	ret

# ---------------------------------------------------------------------------
allset:				        # For method "allSet" DI address, SI row, DX col, CX value
	mov	%rsi, %r8
	xor	%rsi, %rdx
next:
	mov	%rcx, ( %rdi, %rdx, 8 )
	inc	%rsi
    inc	%rdx
	loop	next
	ret

# ---------------------------------------------------------------------------
eleset:	   			# For "set" method: DI address, SI position, DX value
	mov	%rdx, (%rdi, %rsi, 8)
	ret

# ---------------------------------------------------------------------------
eleget:				# For "get" method: DI address, SI position
	mov	( %rdi, %rsi, 8 ), %rax
	ret

# ---------------------------------------------------------------------------
posverify:				# For "get" method: DI address, SI position
	movq $0, %rax
	cmpq %rdi, %rsi
	je equal
	ret

	equal:
	movq $1, %rax
	ret
	
.data


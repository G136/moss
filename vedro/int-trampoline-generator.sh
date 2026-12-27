#!/usr/bin/env sh

BASE_NAME=int-trampoline-generatees
ASSEMBLY=$BASE_NAME.asm
HEADERS=$BASE_NAME.h
SOURCE=$BASE_NAME.c

COLLECT_CONTEXT_SYMBOL="int__collect_context"
C_TRAMP_ARR_SIGNATURE="void (*int__trampolines[256])()"


> $ASSEMBLY
> $HEADERS
> $SOURCE

{
    echo "[BITS 32]"
    echo "[EXTERN $COLLECT_CONTEXT_SYMBOL]"
    echo
} >> $ASSEMBLY

{
    echo "#include \"$HEADERS\""
    printf "%s = {" "$C_TRAMP_ARR_SIGNATURE"
} >> $SOURCE

for i in $(seq 0 255); do

    i_HEX=$(printf "0x%X" "$i")
    TRAMP_SYMBOL="int__trampoline_${i_HEX}"

    {
	echo "[GLOBAL ${TRAMP_SYMBOL}]"
	echo "${TRAMP_SYMBOL}:"
	if { [ 10 -le "$i" ] && [ "$i" -le 14 ]; } \
	       || [ "$i" = 8 ] \
	       || [ "$i" = 17 ] \
	       || [ "$i" = 21 ]; then
	    echo "	; this interrupt has an error code"
	else
	    echo "	push 0xBEEFC0DE ; mock error code"
	fi
	echo "	push ${i_HEX}"
	echo "	jmp $COLLECT_CONTEXT_SYMBOL"
	echo
    } >> $ASSEMBLY
    
    echo "void ${TRAMP_SYMBOL}();" >> $HEADERS

    {
	if [ "$i" -ne 0 ]; then
	    printf ","
	fi
	printf "%s" "${TRAMP_SYMBOL}"
    } >> $SOURCE
done

{
    echo
    echo "extern ${C_TRAMP_ARR_SIGNATURE};"
} >> $HEADERS

echo "};" >> $SOURCE

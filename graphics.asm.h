#ifndef GRAPHICS_H
#define GRAPHICS_H

#define SCREEN_SIZE_BYTES 65536
#define SCREEN_SIZE_WORDS 262144
#define SCREEN_SIZE_WORDS_2x 524288
#define SCREEN_SIZE_WORDS_3x 786432

.data
graphics.layer.which:
  .space SCREEN_SIZE_BYTES

graphics.layer.1:
  .space SCREEN_SIZE_WORDS

graphics.layer.2:
  .space SCREEN_SIZE_WORDS

graphics.layer.3:
  .space SCREEN_SIZE_WORDS

graphics.layer.4:
  .space SCREEN_SIZE_WORDS

#include "include_sprites.asm.h"

.text
.macro graphics.load_dim($width, $height, $x, $y, $aux1, $aux2)
  isub2($aux1, 256, $y, $height)
  bge $aux1, zero, height.complete
  add $height, $height, $aux1
height.complete:
  isub2($aux1, 256, $x, $width)
  mv $aux2, zero
  bge $aux1, zero, width.complete
  neg $aux2, $aux1
  add $width, $width, $aux1
width.complete:
.end_macro

.macro graphics.load_image.impl($image, $which_layer, $x, $y, $layers, $layers.which, $palette, $width, $height, $index, $aux1, $aux2, $aux3)
  andi $aux1, $image, 1
  andi $image, $image, 0xfffffffe
  bne $aux1, zero, inverted
  lw $height, 0($image)
  lw $width,  4($image)
  addi $palette, $image, 8

  neg $aux1, $x
  bge $aux1, $width, end
  neg $aux1, $y
  bge $aux1, $height, end

  bge $y, zero, y.positive
  mul $aux1, $y, $width
  sub $image, $image, $aux1
  add $height, $height, $y
  mv $y, zero
y.positive:
  mv $aux3, zero
  bge $x, zero, x.positive
  neg $aux3, $x
  sub $image, $image, $x
  add $width, $width, $x
  mv $x, zero
x.positive:

  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  slli $aux1, $y, 8
  add $aux1, $x, $aux1
  add $layers.which, $layers.which, $aux1
  slli $aux1, $aux1, 2
  slli $aux2, $which_layer, 18
  add $layers, $layers, $aux1
  add $layers, $layers, $aux2

  graphics.load_dim($width, $height, $x, $y, $aux1, $aux2)
  bge zero, $height, end
  bge zero, $width, end

  addi $image, $image, 40
  mv $index, zero

loop:
  lbu $aux1, 0($image)
  beq $aux1, zero, loop.next
  slli $aux1, $aux1, 2
  add $aux1, $aux1, $palette
  lw $aux1, -4($aux1)
  sw $aux1, 0($layers)
  lbu $aux1, 0($layers.which)
  bge $aux1, $which_layer, loop.next
  sb $which_layer, 0($layers.which)
  
loop.next:
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  addi $image, $image, 1
  bne $index, $width, loop
  add $image, $image, $aux2
  add $image, $image, $aux3
  slli $aux1, $width, 2
  sub $layers, $layers, $aux1
  sub $layers.which, $layers.which, $width
  addi $layers, $layers, 1024
  addi $layers.which, $layers.which, 256
  mv $index, zero
  addi $height, $height, -1
  bne $height, zero, loop
  j end

inverted:
  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  lw $height, 0($image)
  lw $width,  4($image)
  addi $palette, $image, 8
  add $image, $image, $width
  addi $image, $image, -1

  bge $y, zero, inverted.y.positive
  mul $aux1, $y, $width
  sub $image, $image, $aux1
  add $height, $height, $y
  mv $y, zero
inverted.y.positive:
  mv $aux3, zero
  bge $x, zero, inverted.x.positive
  neg $aux3, $x
  add $image, $image, $x
  add $width, $width, $x
  mv $x, zero
inverted.x.positive:

  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  slli $aux1, $y, 8
  add $aux1, $x, $aux1
  add $layers.which, $layers.which, $aux1
  slli $aux1, $aux1, 2
  slli $aux2, $which_layer, 18
  add $layers, $layers, $aux1
  add $layers, $layers, $aux2

  graphics.load_dim($width, $height, $x, $y, $aux1, $aux2)
  bge zero, $height, end
  bge zero, $width, end

  addi $image, $image, 40
  mv $index, zero

inverted.loop:
  lbu $aux1, 0($image)
  beq $aux1, zero, inverted.loop.next
  slli $aux1, $aux1, 2
  add $aux1, $aux1, $palette
  lw $aux1, -4($aux1)
  sw $aux1, 0($layers)
  lbu $aux1, 0($layers.which)
  bge $aux1, $which_layer, inverted.loop.next
  sb $which_layer, 0($layers.which)
  
inverted.loop.next:
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  addi $image, $image, -1
  bne $index, $width, inverted.loop
  slli $aux1, $width, 2
  sub $layers, $layers, $aux1
  sub $layers.which, $layers.which, $width
  add $image, $image, $aux2
  add $image, $image, $aux3
  add $image, $image, $width
  add $image, $image, $width
  addi $layers, $layers, 1024
  addi $layers.which, $layers.which, 256
  mv $index, zero
  addi $height, $height, -1
  bne $height, zero, inverted.loop

end:
.end_macro

.macro graphics.load_image_downup.impl($image, $which_layer, $x, $y, $layers, $layers.which, $palette, $width, $height, $index, $aux1, $aux2, $aux3)
  andi $aux1, $image, 1
  andi $image, $image, 0xfffffffe
  bne $aux1, zero, inverted
  lw $height, 0($image)
  lw $width,  4($image)
  addi $palette, $image, 8
  mul $aux1, $width, $height
  add $image, $image, $aux1
  sub $image, $image, $width

  bge $y, zero, y.positive
  mul $aux1, $y, $width
  add $image, $image, $aux1
  add $height, $height, $y
  mv $y, zero
y.positive:
  mv $aux3, zero
  bge $x, zero, x.positive
  neg $aux3, $x
  sub $image, $image, $x
  add $width, $width, $x
  mv $x, zero
x.positive:

  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  slli $aux1, $y, 8
  add $aux1, $x, $aux1
  add $layers.which, $layers.which, $aux1
  slli $aux1, $aux1, 2
  slli $aux2, $which_layer, 18
  add $layers, $layers, $aux1
  add $layers, $layers, $aux2

  graphics.load_dim($width, $height, $x, $y, $aux1, $aux2)
  bge zero, $height, end
  bge zero, $width, end

  addi $image, $image, 40
  mv $index, zero

loop:
  lbu $aux1, 0($image)
  beq $aux1, zero, loop.next
  slli $aux1, $aux1, 2
  add $aux1, $aux1, $palette
  lw $aux1, -4($aux1)
  sw $aux1, 0($layers)
  lbu $aux1, 0($layers.which)
  bge $aux1, $which_layer, loop.next
  sb $which_layer, 0($layers.which)
 
loop.next:
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  addi $image, $image, 1
  bne $index, $width, loop
  slli $aux1, $width, 2
  sub $layers, $layers, $aux1
  sub $layers.which, $layers.which, $width
  addi $layers, $layers, 1024
  addi $layers.which, $layers.which, 256
  sub $image, $image, $aux2
  sub $image, $image, $aux3
  sub $image, $image, $width
  sub $image, $image, $width
  mv $index, zero
  addi $height, $height, -1
  bne $height, zero, loop
  j end

inverted:
  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  slli $y, $y, 8
  add $x, $x, $y
  add $layers.which, $layers.which, $x
  slli $x, $x, 2
  slli $aux1, $which_layer, 18
  add $layers, $layers, $x
  add $layers, $layers, $aux1
  lw $height, 0($image)
  lw $width,  4($image)
  addi $palette, $image, 8
  addi $image, $image, 40
  mul $aux1, $width, $height
  add $image, $image, $aux1
  addi $image, $image, -1
  mv $index, zero

inverted.loop:
  lbu $aux1, 0($image)
  beq $aux1, zero, inverted.loop.next
  slli $aux1, $aux1, 2
  add $aux1, $aux1, $palette
  lw $aux1, -4($aux1)
  sw $aux1, 0($layers)
  lbu $aux1, 0($layers.which)
  bge $aux1, $which_layer, inverted.loop.next
  sb $which_layer, 0($layers.which)
  
inverted.loop.next:
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  addi $image, $image, -1
  bne $index, $width, inverted.loop
  slli $aux1, $width, 2
  sub $layers, $layers, $aux1
  sub $layers.which, $layers.which, $width
  addi $layers, $layers, 1024
  addi $layers.which, $layers.which, 256
  mv $index, zero
  addi $height, $height, -1
  bne $height, zero, inverted.loop

end:
.end_macro

.macro graphics.load_image_partial.impl($image, $which_layer, $x, $y, $h, $w, $layers, $layers.which, $palette, $width, $height, $index, $aux1)
  beq $h, zero, end
  andi $aux1, $image, 1
  andi $image, $image, 0xfffffffe
  bne $aux1, zero, inverted

  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  slli $y, $y, 8
  add $x, $x, $y
  add $layers.which, $layers.which, $x
  slli $x, $x, 2
  slli $aux1, $which_layer, 18
  add $layers, $layers, $x
  add $layers, $layers, $aux1
  lw $height, 0($image)
  lw $width,  4($image)
  addi $palette, $image, 8
  addi $image, $image, 40
  mv $index, zero

loop:
  lbu $aux1, 0($image)
  beq $aux1, zero, loop.next
  slli $aux1, $aux1, 2
  add $aux1, $aux1, $palette
  lw $aux1, -4($aux1)
  sw $aux1, 0($layers)
  lbu $aux1, 0($layers.which)
  bge $aux1, $which_layer, loop.next
  sb $which_layer, 0($layers.which)
  
loop.next:
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  addi $image, $image, 1
  bne $index, $w, loop
  slli $aux1, $width, 2
  sub $layers, $layers, $aux1
  sub $layers.which, $layers.which, $width
  addi $layers, $layers, 1024
  addi $layers.which, $layers.which, 256
  mv $index, zero
  addi $h, $h, -1
  bne $h, zero, loop
  j end

inverted:
  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  slli $y, $y, 8
  add $x, $x, $y
  add $layers.which, $layers.which, $x
  slli $x, $x, 2
  slli $aux1, $which_layer, 18
  add $layers, $layers, $x
  add $layers, $layers, $aux1
  lw $height, 0($image)
  lw $width,  4($image)
  addi $palette, $image, 8
  addi $image, $image, 40
  add $image, $image, $width
  addi $image, $image, -1
  mv $index, zero

inverted.loop:
  lbu $aux1, 0($image)
  beq $aux1, zero, inverted.loop.next
  slli $aux1, $aux1, 2
  add $aux1, $aux1, $palette
  lw $aux1, -4($aux1)
  sw $aux1, 0($layers)
  lbu $aux1, 0($layers.which)
  bge $aux1, $which_layer, inverted.loop.next
  sb $which_layer, 0($layers.which)
  
inverted.loop.next:
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  addi $image, $image, -1
  bne $index, $w, inverted.loop
  slli $aux1, $width, 2
  sub $layers, $layers, $aux1
  sub $layers.which, $layers.which, $width
  add $image, $image, $width
  add $image, $image, $width
  addi $layers, $layers, 1024
  addi $layers.which, $layers.which, 256
  mv $index, zero
  addi $h, $h, -1
  bne $h, zero, inverted.loop

end:
.end_macro

.macro graphics.clear_image.impl($image, $which_layer, $x, $y, $layers, $layers.which, $width, $height, $index, $layer.offset, $layer2x.offset, $aux1, $aux2)
  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  lw $height, 0($image)
  lw $width,  4($image)

  neg $aux1, $x
  bge $aux1, $width, end
  neg $aux1, $y
  bge $aux1, $height, end

  bge $y, zero, y.positive
  add $height, $height, $y
  mv $y, zero
y.positive:
  bge $x, zero, x.positive
  add $width, $width, $x
  mv $x, zero
x.positive:

  slli $aux1, $y, 8
  add $aux1, $x, $aux1
  add $layers.which, $layers.which, $aux1
  slli $aux1, $aux1, 2
  slli $aux2, $which_layer, 18
  add $layers, $layers, $aux1
  add $layers, $layers, $aux2

  graphics.load_dim($width, $height, $x, $y, $aux1, $aux2)
  bge zero, $height, end
  bge zero, $width, end
  mv $index, zero

  li $layer.offset, -SCREEN_SIZE_WORDS
  li $layer2x.offset, -SCREEN_SIZE_WORDS_2x
  li $aux2, 0xff000000

loop:
  sw zero, 0($layers)
  lbu $aux1, 0($layers.which)
  bne $aux1, $which_layer, loop.next
  mv $aux1, $which_layer
  beq $aux1, zero, loop.next
  addi $aux1, $aux1, -1
  beq $aux1, zero, loop.layer2
  addi $aux1, $aux1, -1
  beq $aux1, zero, loop.layer3
loop.layer4:
  add $aux1, $layers, $layer.offset
  lw $aux1, 0($aux1)
  and $aux1, $aux1, $aux2
  beq $aux1, zero, loop.layer4.b
  li $aux1, 2
  sb $aux1, 0($layers.which)
  j loop.next
loop.layer4.b:
  add $aux1, $layers, $layer2x.offset
  lw $aux1, 0($aux1)
  and $aux1, $aux1, $aux2
  beq $aux1, zero, loop.layer4.c
  li $aux1, 1
  sb $aux1, 0($layers.which)
  j loop.next
loop.layer4.c:
  sb zero, 0($layers.which)
  j loop.next
  
loop.layer3:
  add $aux1, $layers, $layer.offset
  lw $aux1, 0($aux1)
  and $aux1, $aux1, $aux2
  beq $aux1, zero, loop.layer3.b
  li $aux1, 1
  sb $aux1, 0($layers.which)
  j loop.next
loop.layer3.b:
  sb zero, 0($layers.which)
  j loop.next
  
loop.layer2:
  sb zero, 0($layers.which)
  
loop.next:
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  bne $index, $width, loop
  slli $aux1, $width, 2
  sub $layers, $layers, $aux1
  sub $layers.which, $layers.which, $width
  addi $layers, $layers, 1024
  addi $layers.which, $layers.which, 256
  mv $index, zero
  addi $height, $height, -1
  bne $height, zero, loop

end:
.end_macro

.macro graphics.clear_image_partial.impl($image, $which_layer, $x, $y, $h, $w, $layers, $layers.which, $width, $height, $index, $aux1, $aux2)
  beq $h, zero, end
  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  slli $y, $y, 8
  add $x, $x, $y
  add $layers.which, $layers.which, $x
  slli $x, $x, 2
  slli $aux1, $which_layer, 18
  add $layers, $layers, $x
  add $layers, $layers, $aux1
  lw $height, 0($image)
  lw $width,  4($image)
  mv $index, zero

loop:
  sw zero, 0($layers)
  lbu $aux1, 0($layers.which)
  bne $aux1, $which_layer, loop.next
  mv $aux1, $which_layer
  beq $aux1, zero, loop.next
  addi $aux1, $aux1, -1
  beq $aux1, zero, loop.layer2
  addi $aux1, $aux1, -1
  beq $aux1, zero, loop.layer3
loop.layer4:
  li $aux1, -SCREEN_SIZE_WORDS
  add $aux1, $layers, $aux1
  lw $aux1, 0($aux1)
  li $aux2, 0xff000000
  and $aux1, $aux1, $aux2
  beq $aux1, zero, loop.layer4.b
  li $aux1, 2
  sb $aux1, 0($layers.which)
  j loop.next
loop.layer4.b:
  li $aux1, -SCREEN_SIZE_WORDS_2x
  add $aux1, $layers, $aux1
  lw $aux1, 0($aux1)
  li $aux2, 0xff000000
  and $aux1, $aux1, $aux2
  beq $aux1, zero, loop.layer4.c
  li $aux1, 1
  sb $aux1, 0($layers.which)
  j loop.next
loop.layer4.c:
  sb zero, 0($layers.which)
  j loop.next
  
loop.layer3:
  li $aux1, -SCREEN_SIZE_WORDS
  add $aux1, $layers, $aux1
  lw $aux1, 0($aux1)
  li $aux2, 0xff000000
  and $aux1, $aux1, $aux2
  beq $aux1, zero, loop.layer3.b
  li $aux1, 1
  sb $aux1, 0($layers.which)
  j loop.next
loop.layer3.b:
  sb zero, 0($layers.which)
  j loop.next
  
loop.layer2:
  sb zero, 0($layers.which)
  
loop.next:
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  bne $index, $w, loop
  slli $aux1, $width, 2
  sub $layers, $layers, $aux1
  sub $layers.which, $layers.which, $width
  addi $layers, $layers, 1024
  addi $layers.which, $layers.which, 256
  mv $index, zero
  addi $h, $h, -1
  bne $h, zero, loop
end:
.end_macro


.macro graphics.show.impl($graphics, $layers, $layers.which, $color, $index, $aux1)
  la $graphics, static_data
  la $layers, graphics.layer.1 
  la $layers.which, graphics.layer.which
  li $index, SCREEN_SIZE_BYTES
loop:
  lbu $aux1, 0($layers.which)
  slli $aux1, $aux1, 18
  add $aux1, $layers, $aux1
  lw $color, 0($aux1)
  sw $color, 0($graphics)
  addi $graphics, $graphics, 4
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, -1
  bne $index, zero, loop
.end_macro

.macro graphics.show_area.impl($x, $y, $height, $width, $graphics, $layers, $layers.which, $color, $index, $aux1, $aux2)
  la $graphics, static_data
  la $layers, graphics.layer.1 
  la $layers.which, graphics.layer.which

  neg $aux1, $x
  bge $aux1, $width, end
  neg $aux1, $y
  bge $aux1, $height, end

  bge $y, zero, y.positive
  add $height, $height, $y
  mv $y, zero
y.positive:
  bge $x, zero, x.positive
  add $width, $width, $x
  mv $x, zero
x.positive:

  slli $aux1, $y, 8
  add $aux1, $x, $aux1
  add $layers.which, $layers.which, $aux1
  slli $aux1, $aux1, 2
  add $layers, $layers, $aux1
  add $graphics, $graphics, $aux1

  graphics.load_dim($width, $height, $x, $y, $aux1, $aux2)
  bge zero, $height, end
  bge zero, $width, end
  mv $index, zero


loop:
  lbu $aux1, 0($layers.which)
  slli $aux1, $aux1, 18
  add $aux1, $layers, $aux1
  lw $color, 0($aux1)
  lw $aux1, 0($graphics)
  beq $color, $aux1, loop.next
  sw $color, 0($graphics)
loop.next:
  addi $graphics, $graphics, 4
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  bne $index, $width, loop
  slli $aux1, $width, 2
  sub $layers, $layers, $aux1
  sub $graphics, $graphics, $aux1
  sub $layers.which, $layers.which, $width
  addi $layers, $layers, 1024
  addi $graphics, $graphics, 1024
  addi $layers.which, $layers.which, 256
  mv $index, zero
  addi $height, $height, -1
  bne $height, zero, loop

end:
.end_macro

graphics.clear_image:
  push_sp.2(s0, s1)
  graphics.clear_image.impl(a0, a1, a2, a3, t0, t1, t2, t3, t4, s0, s1, t5, t6)
  pull_sp.2(s0, s1)
  jr ra

graphics.clear_image_partial:
  graphics.clear_image_partial.impl(a0, a1, a2, a3, a4, a5, t0, t1, t2, t3, t4, t5, t6)
  jr ra

graphics.mario.load_image:
  la t0, mario.last_sprite
  sw a0, 0(t0)
  lw t0, mario.invulnerability
  andi t0, t0, 1
  beq t0, zero, graphics.load_image
  jr ra

graphics.load_image:
  graphics.load_image.impl(a0, a1, a2, a3, a4, a5, t0, t1, t2, t3, t4, t5, t6)
  jr ra

graphics.load_image_downup:
  graphics.load_image_downup.impl(a0, a1, a2, a3, a4, a5, t0, t1, t2, t3, t4, t5, t6)
  jr ra

graphics.load_image_partial:
  graphics.load_image_partial.impl(a0, a1, a2, a3, a4, a5, t0, t1, t2, t3, t4, t5, t6)
  jr ra

graphics.show:
  graphics.show.impl(t0, t1, t2, t3, t4, t5)
  jr ra

graphics.show_area:
  graphics.show_area.impl(a0, a1, a2, a3, t0, t1, t2, t3, t4, t5, t6)
  jr ra


#endif

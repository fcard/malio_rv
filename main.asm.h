#define KEYBOARD_ADDR 0xffff0004
#define KEYBOARD_READY_BIT 0xffff0000

#ifndef NO_BUSY_WAIT
#define NO_BUSY_WAIT 0
#endif

.data
static_data:
  .space 262144

.text
_start:
  call main
  li a7, 10
  ecall

#include "macros.asm.h"
#include "graphics.asm.h"
#include "interactions.asm.h"
#include "brick.asm.h"
#include "question_block.asm.h"
#include "coin.asm.h"
#include "coin_ui.asm.h"
#include "mushroom.asm.h"
#include "fire_flower.asm.h"
#include "fireball.asm.h"
#include "goomba.asm.h"

.macro main.load_ground($x, $y, $endpoint, $one, $collision_boxes, $collision_address)
  li $x, 0
  li $y, 224
  li $endpoint, 256
  li $one, 1
  la $collision_boxes, collision_boxes

ground_loop:
  graphics.load_image.ir(Sprites.ground, 1, $x, $y)
  collision_boxes.get_address.aligned.waddr($collision_address, $collision_boxes, $x, $y)
  sb $one, 0($collision_address)

  addi $x, $x, 16
  bne $x, $endpoint, ground_loop
  mv $x, zero
  addi $y, $y, 16
  bne $y, $endpoint, ground_loop
.end_macro

.macro main.load_bricks($x, $y, $x.endpoint, $y.endpoint, $one, $two, $collision_boxes, $bricks, $aux)
  li $x, 88
  li $y, 112
  li $x.endpoint, 168
  li $y.endpoint, 208
  li $one, 1
  li $two, 2
  la $collision_boxes, collision_boxes
  la $bricks, bricks
brick_loop:
  graphics.load_image.ir(Sprites.brick, 1, $x, $y)
  collision_boxes.get_address.aligned.waddr($aux, $collision_boxes, $x, $y)
  sb $one, 0($aux)

  bricks.get_address.aligned.waddr($aux, $bricks, $x, $y)
  sb $one, 0($aux)
  sb $two, 1($aux)

  addi $x, $x, 16
  bne $x, $x.endpoint, brick_loop
  li $x, 56
  addi $x.endpoint, $x.endpoint, 32
  addi $y, $y, 48
  bne $y, $y.endpoint, brick_loop

  set2.i.b($collision_boxes, 117, $collision_boxes, 163, -16)
  set2.i.b($collision_boxes, 122, $collision_boxes, 172, 16)

  set.i.b($bricks, 239, 3)
  set.i.b($bricks, 240, 4)

  set2.i.b($bricks, 331, $bricks, 339, 7)
  set2.i.b($bricks, 332, $bricks, 340, 8)

  set.i.b($bricks, 335, 9)
  set.i.b($bricks, 336, 10)

  la a7, goomba.interaction
  li a0, 120
  li a1, 144
  li a2, 0
  li a3, 1
  call interactions.add

  la a7, question_block.interaction
  li a0, 120
  li a1, 112
  li a2, 0
  addi a3, $bricks, 239
  call interactions.add

  la a7, coin.interaction.animate
  li a0, 88
  li a1, 136
  li a2, 0
  call interactions.add

  la a7, coin.interaction.animate
  li a0, 120
  li a1, 136
  li a2, 0
  call interactions.add

  la a7, coin.interaction.animate
  li a0, 152
  li a1, 136
  li a2, 0
  call interactions.add
  
  la a7, coin_ui.interaction
  li a0, 24
  li a1, 24
  call interactions.add

  la a0, Sprites.question_block
  li a1, 1
  li a2, 120
  li a3, 112
  call graphics.load_image

  la a0, Sprites.BG.Bush
  li a1, 1
  li a2, 16
  li a3, 208
  call graphics.load_image

  la a0, Sprites.BG.SmallBush
  li a1, 1
  li a2, 112
  li a3, 208
  jal graphics.load_image

  la a0, Sprites.BG.Mountain
  li a1, 1
  li a2, 164
  li a3, 175
  call graphics.load_image

  la a0, Sprites.BG.Cloud
  li a1, 1
  li a2, 48
  li a3, 48
  call graphics.load_image

  la a0, Sprites.BG.Cloud
  li a1, 1
  li a2, 172
  li a3, 80
  call graphics.load_image
.end_macro

.macro main.loop.keyboard_check($aux1)
  load.w($aux1, KEYBOARD_READY_BIT) 
  set.w ($aux1, keyboard.ready_bit)
  beq $aux1, zero, end
  load.w($aux1, KEYBOARD_ADDR)
  set.w ($aux1, keyboard.last_input)
end:
.end_macro

.macro main.loop.death_check($mario.x, $mario.y, $mario.speed_y, $aux1, $main.loop)
  lw $aux1, mario.death_frame
  beq $aux1, zero, next

  addi $aux1, $aux1, -1
  set.w($aux1, mario.death_frame)
  blt zero, $aux1, death.loop
  li a7, 10
  ecall

death.loop:
  lw $mario.x, mario.x
  lw $mario.y, mario.y
  lw $mario.speed_y, mario.speed_y
  bgei $mario.y, 256, death.no_show
  bgei $aux1, 300, death.no_speed_change
  bgei $mario.speed_y, 24, death.no_speed_change
  addi $mario.speed_y, $mario.speed_y, 1
  set.w $mario.speed_y, mario.speed_y

death.no_speed_change:
  srai $mario.speed_y, $mario.speed_y, 3
  la a0, Sprites.Mario.Dead
  li a1, 2
  mv a2, $mario.x
  mv a3, $mario.y
  call graphics.clear_image

  add $mario.y, $mario.y, $mario.speed_y
  la a0, Sprites.Mario.Dead
  li a1, 2
  mv a2, s1
  mv a3, s2
  call graphics.load_image

  mv a0, $mario.x
  sub a1, $mario.y, $mario.speed_y
  li a2, 36
  li a3, 16
  call graphics.show_area

  set.w($mario.y, mario.y)
  j $main.loop

death.no_show:
  la a0, Sprites.Mario.Dead
  li a1, 2
  mv a2, $mario.x
  li a3, 224
  call graphics.clear_image

  mv a0, $mario.x
  li a1, 224
  li a2, 32
  li a3, 16
  call graphics.show_area

  j $main.loop
next:
.end_macro

.macro main.loop.invulnerability($aux1)
  lw $aux1, mario.invulnerability
  beq $aux1, zero, next
  addi $aux1, $aux1, -1
  set.w $aux1, mario.invulnerability

  lw a0, mario.last_sprite
  li $aux1, 0xfffffffe
  and a0, a0, $aux1
  li a1, 2
  lw a2, mario.x
  lw a3, mario.y
  call graphics.clear_image

  lw a0, mario.last_sprite
  li a1, 2
  lw a2, mario.x
  lw a3, mario.y
  call graphics.mario.load_image

  lw a0, mario.x
  lw a1, mario.y
  li a2, 32
  li a3, 16
  call graphics.show_area
next:
.end_macro

.macro main.loop.shrinking($mario.x, $mario.y, $aux1, $aux2, $saux1, $main.loop)
  lw $aux1, mario.shrink_frame
  beq $aux1, zero, next
  addi $aux1, $aux1, -1
  set.w $aux1, mario.shrink_frame
  blt zero, $aux1, shrink

  set.w zero, mario.animation
  set.w zero, mario.big
  set.w zero, mario.fire_flower
  set.w zero, mario.animation.stand
  set.w zero, mario.fire_throw_frame
  set.i.w(1, mario.animation.run)
  set.i.w(4, mario.animation.jump)

  la $aux1, Sprites.Mario.Standing
  set.w $aux1, mario.sprite.stand

  la $aux1, Sprites.Mario.Jump
  set.w $aux1, mario.sprite.jump
  j $main.loop

shrink:
  lw $mario.x, mario.x
  lw $mario.y, mario.y
  addi $saux1, $aux1, -1
  la a0, Sprites.Mario.Standing
  li a1, 2
  mv a2, $mario.x
  mv a3, $mario.y
  call graphics.clear_image

  li $aux2, 6
  div $aux2, $saux1, $aux2
  slli $aux2, $aux2, 2
  la $aux1, mario.shrink_animation
  add $aux1, $aux1, $aux2
  lw a0, 0($aux1)
  lw $aux1, mario.direction
  add a0, a0, $aux1
  li a1, 2
  mv a2, $mario.x
  mv a3, $mario.y
  call graphics.mario.load_image

  mv a0, $mario.x
  mv a1, $mario.y
  li a2, 32 
  li a3, 16
  call graphics.show_area
  j $main.loop

next:
.end_macro


.macro main.loop.grow($mario.x, $mario.y, $aux1, $aux2, $saux1, $main.loop)
  lw $aux1, mario.big
  bne $aux1, zero, next
  lw $aux1, mario.grow_frame
  beq $aux1, zero, next
  addi $aux2, $aux1, -1
  set.w($aux2, mario.grow_frame)
  blt zero, $aux2, grow.animation

  set.w(zero, mario.animation)
  set.i.w(1, mario.big)
  set.i.w(2, mario.animation.stand)
  set.i.w(3, mario.animation.run)
  set.i.w(5, mario.animation.jump)

  la $aux2, Sprites.Mario.StandingSuper
  set.w($aux2, mario.sprite.stand)

  la $aux2, Sprites.Mario.JumpSuper
  set.w($aux2, mario.sprite.jump)

  j $main.loop

grow.animation:
  lw $mario.x, mario.x
  lw $mario.y, mario.y
  addi $saux1, $aux1, -1
  la a0, Sprites.Mario.Standing
  li a1, 2
  mv a2, $mario.x
  mv a3, $mario.y
  call graphics.clear_image

  li $aux2, 6
  div $aux2, $saux1, $aux2
  slli $aux2, $aux2, 2
  la $aux1, mario.grow_animation
  add $aux1, $aux1, $aux2
  lw a0, 0($aux1)
  lw $aux1, mario.direction
  add a0, a0, $aux1
  li a1, 2
  mv a2, $mario.x
  mv a3, $mario.y
  call graphics.mario.load_image

  mv a0, $mario.x
  mv a1, $mario.y
  li a2, 32 
  li a3, 16
  jal graphics.show_area
  j $main.loop

next:
.end_macro

.macro main.loop.fire($mario.x, $mario.y, $aux1, $aux2, $saux1, $main.loop)
  lw $aux1, mario.grow_frame
  beq $aux1, zero, next
  addi $aux2, $aux1, -1
  set.w($aux2, mario.grow_frame)
  blt zero, $aux2, fire.animation

  set.w(zero, mario.animation)
  set.i.w(1, mario.fire_flower)
  set.i.w(6, mario.animation.stand)
  set.i.w(7, mario.animation.run)
  set.i.w(8, mario.animation.jump)

  la $aux2, Sprites.Mario.StandingFire
  set.w($aux2, mario.sprite.stand)

  la $aux2, Sprites.Mario.JumpFire
  set.w($aux2, mario.sprite.jump)
  j $main.loop

fire.animation:
  lw $mario.x, mario.x
  lw $mario.y, mario.y
  addi $saux1, $aux1, -1
  la a0, Sprites.Mario.Standing
  li a1, 2
  mv a2, $mario.x
  mv a3, $mario.y
  call graphics.clear_image

  li $aux2, 6
  div $aux2, $saux1, $aux2
  slli $aux2, $aux2, 2
  la $aux1, mario.flash_animation
  add $aux1, $aux1, $aux2
  lw a0, 0($aux1)
  lw $aux1, mario.direction
  add a0, a0, $aux1
  li a1, 2
  mv a2, $mario.x
  mv a3, $mario.y
  call graphics.mario.load_image

  mv a0, $mario.x
  mv a1, $mario.y
  li a2, 32 
  li a3, 16
  call graphics.show_area
  j $main.loop
next:
.end_macro  

.macro main.loop.fire_throw($aux1, $aux2, $main.loop)
  lw $aux1, mario.fire_flower
  beq $aux1, zero, next
  lw $aux1, mario.fire_throw_frame
  beq $aux1, zero, next
  addi $aux2, $aux1, -1
  set.w($aux2, mario.fire_throw_frame)
  blt zero, $aux2, next

  set.w(zero, mario.animation)
  set.i.w(1, mario.fire_flower)
  set.i.w(6, mario.animation.stand)
  set.i.w(7, mario.animation.run)
  set.i.w(8, mario.animation.jump)

  la $aux2, Sprites.Mario.StandingFire
  set.w($aux2, mario.sprite.stand)

  la $aux2, Sprites.Mario.JumpFire
  set.w($aux2, mario.sprite.jump)

  j $main.loop
next:
.end_macro

.macro main.loop.interactions($interactions, $aux1, $main.loop)
  la $interactions, interactions
loop.start:
  set.i.w(0x7fffffff, interaction_last_removed)
  lw $aux1, 0($interactions)
  beq $aux1, zero, post_interactions
  mv a7, $interactions
  lw a0, 4($interactions)
  lw a1, 8($interactions)
  lw a2, 12($interactions)
  lw a3, 16($interactions)
  jalr $aux1
  lw $aux1, interaction_last_removed
  bge $interactions, $aux1, loop.start
  addi $interactions, $interactions, 20
  j loop.start
post_interactions:
  lw $aux1, return_to_loop_start
  beq $aux1, zero, continue
  set.w(zero, return_to_loop_start)
  j $main.loop
continue:
.end_macro

.macro main.loop.movement($mario.x, $mario.y, $mario.speed_x, $mario.speed_y, $aux1, $aux2, $aux3, $saux1, $saux2, $saux3, $main.loop)
  lw $mario.x, mario.x
  lw $mario.y, mario.y
  lw $mario.speed_y, mario.speed_y
  add $aux1, $mario.y, $mario.speed_y
  bge $aux1, zero, jumping_falling
  set.w(zero, mario.speed_y)
  mv $mario.speed_y, zero
jumping_falling:
  bne $mario.speed_y, zero, jumping_falling.yes
  collision_boxes.get_address($aux1, $mario.x, $mario.y)
  lb $aux1, 32($aux1)
  bne $aux1, zero, ground

jumping_falling.yes:
  beqar(keyboard.ready_bit, zero, jumping_falling.continue)
  bneai(keyboard.last_input, 'j', jumping_falling.continue)
  beqar(mario.fire_flower, zero, jumping_falling.continue)
  bgeai(fireball.count, 2, jumping_falling.continue)
  call throw_fireball.func

jumping_falling.continue:
  transfer.w(mario.animation.jump, mario.animation)
  set.w(zero, mario.animation_frame)
  bgei($mario.speed_y, 40, jumping_falling.no_speed_change)
  beq $mario.speed_y, zero, jumping_falling.speed_change
  remai($aux1, frame_count, 3)
  beq $aux1, zero, jumping_falling.no_speed_change
jumping_falling.speed_change:
  addi $mario.speed_y, $mario.speed_y, 1
  set.w($mario.speed_y, mario.speed_y)
  bgei($mario.speed_y, 1, jumping_falling.no_speed_change)
  bgei($mario.speed_x, 4, jumping_falling.no_speed_change)
  blti($mario.speed_x, -3,jumping_falling.no_speed_change)
  mv $saux1, zero
  bnear(keyboard.ready_bit, zero, jumping_falling.air_control.without_input)
  lw $aux2, no_input_timer
  addi $saux1, $aux2, 1
  bgei($aux1, 3, jumping_falling.air_control.with_input)
jumping_falling.air_control.without_input:
  lw $aux2, keyboard.last_input
jumping_falling.air_control.with_input:
  beqi($aux2, 'd', jumping_falling.air_control.right)
  beqi($aux2, 'D', jumping_falling.air_control.right)
  beqi($aux2, 'a', jumping_falling.air_control.left)
  beqi($aux2, 'A', jumping_falling.air_control.left)
  j jumping_falling.no_speed_change
  
jumping_falling.air_control.right:
  inc($mario.speed_x)
  set.w($mario.speed_x, mario.speed_x)
  j jumping_falling.no_speed_change

jumping_falling.air_control.left:
  dec($mario.speed_x)
  set.w($mario.speed_x, mario.speed_x)

jumping_falling.no_speed_change:
  set.w($saux1, no_input_timer)
  mv $saux1, $mario.speed_y
  srai $mario.speed_y, $mario.speed_y, 3
  beq $mario.speed_x, zero, jumping_falling.go
  srai $mario.speed_x, $mario.speed_x, 2
  bne $mario.speed_x, zero, jumping_falling.go
  li $mario.speed_x, 1
jumping_falling.go:
  add $aux1, $mario.x, $mario.speed_x
  blt $aux1, zero, jumping_falling.collision_check.left_screen_extreme
  bgei($aux1, 240, jumping_falling.collision_check.right_screen_extreme)
  j jumping_falling.collision_check

jumping_falling.collision_check.left_screen_extreme:
  graphics.clear_image.ir(Sprites.Mario.Jump, 2, $mario.x, $mario.y)

  addi a0, $mario.x, 16
  mv a1, $mario.y
  li a2, 40
  li a3, 8
  call graphics.show_area

  mv $aux1, zero
  mv $mario.x, zero
  mv $mario.speed_x, zero
  j jumping_falling.collision_check
  
jumping_falling.collision_check.right_screen_extreme:
  graphics.clear_image.ir(Sprites.Mario.Jump, 2, $mario.x, $mario.y)

  addi a0, $mario.x, -8
  mv a1, $mario.y
  li a2, 40
  li a3, 8
  call graphics.show_area

  li $aux1, 240
  li $mario.x, 240
  mv $mario.speed_x, zero

jumping_falling.collision_check:
  blt $mario.speed_y, zero, jumping_falling.collision_check.up
  blt zero, $mario.speed_y, jumping_falling.collision_check.down
  j jumping_falling.collision_check.horizontal

jumping_falling.collision_check.up:
  collision_boxes.get_address.sp($saux2, $mario.x, $mario.y, $mario.speed_x, $mario.speed_y)
  bnear(mario.big, zero, jumping_falling.collision_check.up.big)
  addi $saux2, $saux2, 16

jumping_falling.collision_check.up.big:
  lb $aux1, 0($saux2)
  bne $aux1, zero, jumping_falling.collision_check.up.collided
  j jumping_falling.collision_check.horizontal
  
jumping_falling.collision_check.up.collided:
  mv $saux3, $mario.y
  srai $mario.y, $mario.y, 4
  slli $mario.y, $mario.y, 4

  add a0, $mario.x, $mario.speed_x
  addi a0, a0, 8
  srai a0, a0, 4
  slli a0, a0, 4
  srai a1, $mario.y, 4
  slli a1, a1, 4

  beqar(mario.big, zero, jumping_falling.collision_check.up.small)
  addi a1, a1, -16

jumping_falling.collision_check.up.small:
  add $aux2, $mario.x, $mario.speed_x
  addi $aux2, $aux2, 8
  li $aux3, 8
  beqi($aux1, 16, jumping_falling.collision_check.up.brick_right_edge)
  beqi($aux1, -16, jumping_falling.collision_check.up.brick_left_edge)
  j jumping_falling.collision_check.up.brick

jumping_falling.collision_check.up.brick_right_edge:
  andi $aux2, $aux2, 15 
  blti($aux2, 8, jumping_falling.collision_check.up.brick)
  mv $aux3, zero
  j jumping_falling.collision_check.up.brick

jumping_falling.collision_check.up.brick_left_edge:
  andi $aux2, $aux2, 15 
  bgei($aux2, 8, jumping_falling.collision_check.up.brick)
  li $aux3, 16

jumping_falling.collision_check.up.brick:
  add $aux3, $aux3, $mario.x
  add $aux3, $aux3, $mario.speed_x
  bricks.get_address.aligned($aux2, $aux3, a1)
  lbu $aux3, 0($aux2)
  beqi($aux3, 1, jumping_falling.collision_check.up.brick_hit.left)
  beqi($aux3, 2, jumping_falling.collision_check.up.brick_hit.right)
  beqi($aux3, 3, jumping_falling.collision_check.up.question_block_hit.left)
  beqi($aux3, 4, jumping_falling.collision_check.up.question_block_hit.right)
  beqi($aux3, 5, jumping_falling.collision_check.up.empty_question_block_hit.left)
  beqi($aux3, 6, jumping_falling.collision_check.up.empty_question_block_hit.right)
  beqi($aux3, 7, jumping_falling.collision_check.up.coin_brick_hit.left)
  beqi($aux3, 8, jumping_falling.collision_check.up.coin_brick_hit.right)
  beqi($aux3, 9, jumping_falling.collision_check.up.powerup_brick_hit.left)
  beqi($aux3, 10, jumping_falling.collision_check.up.powerup_brick_hit.right)
  j jumping_falling.collision_check.up.show

jumping_falling.collision_check.up.brick_hit.left:
  addi a0, a0, 8
  beqar(mario.big, zero, jumping_falling.collision_check.up.brick_hit_add_interaction)
  sb zero, 0($aux2)
  sb zero, 1($aux2)
  j jumping_falling.collision_check.up.brick_break.left
  
jumping_falling.collision_check.up.brick_hit.right:
  addi a0, a0, -8
  beqar(mario.big, zero, jumping_falling.collision_check.up.brick_hit_add_interaction)
  sb zero, -1($aux2)
  sb zero, 0($aux2)
  j jumping_falling.collision_check.up.brick_break.right

jumping_falling.collision_check.up.question_block_hit.left:
  set.i.b($aux2, 0, 5)
  set.i.b($aux2, 1, 6)

  la a7, mushroom.interaction
  lw t0, mario.big
  beq t0, zero, jumping_falling.collision_check.up.question_block_hit.left.mush
  la a7, fire_flower.interaction
jumping_falling.collision_check.up.question_block_hit.left.mush:
  addi a0, a0, 8
  mv a2, zero
  li a3, 1 
  call interactions.add
  
  j jumping_falling.collision_check.up.show_and_zero_y_speed

jumping_falling.collision_check.up.question_block_hit.right:
  set.i.b($aux2, -1, 5)
  set.i.b($aux2,  0, 6)

  la a7, mushroom.interaction
  lw t0, mario.big
  beq t0, zero, jumping_falling.collision_check.up.question_block_hit.right.mush
  la a7, fire_flower.interaction
jumping_falling.collision_check.up.question_block_hit.right.mush:
  addi a0, a0, -8
  mv a2, zero
  li a3, -1 
  call interactions.add
  
  j jumping_falling.collision_check.up.show_and_zero_y_speed

jumping_falling.collision_check.up.coin_brick_hit.left:
  inc.a(coins)
  set.i.b($aux2, 0, 5)
  set.i.b($aux2, 1, 6)

  la a7, coin.interaction.bounce
  addi a0, a0, 8
  addi a1, a1, -16
  li a2, -40
  jal interactions.add

  addi a1, a1, 16
  j jumping_falling.collision_check.up.empty_question_block.bounce
  
jumping_falling.collision_check.up.coin_brick_hit.right:
  inc.a(coins)
  set.i.b($aux2, -1, 5)
  set.i.b($aux2,  0, 6)

  la a7, coin.interaction.bounce
  addi a0, a0, -8
  addi a1, a1, -16
  li a2, -40
  jal interactions.add

  addi a1, a1, 16
  j jumping_falling.collision_check.up.empty_question_block.bounce
  
jumping_falling.collision_check.up.powerup_brick_hit.left:
  inc.a(coins)
  set.i.b($aux2, 0, 5)
  set.i.b($aux2, 1, 6)

  la a7, mushroom.interaction
  lw t0, mario.big
  beq t0, zero, jumping_falling.collision_check.up.powerup_brick_hit.left.mush
  la a7, fire_flower.interaction
jumping_falling.collision_check.up.powerup_brick_hit.left.mush:
  addi a0, a0, 8
  mv a2, zero
  li a3, -1 
  call interactions.add
  
  j jumping_falling.collision_check.up.empty_question_block.bounce
  
jumping_falling.collision_check.up.powerup_brick_hit.right:
  inc.a(coins)
  set.i.b($aux2, -1, 5)
  set.i.b($aux2,  0, 6)

  la a7, mushroom.interaction
  lw t0, mario.big
  beq t0, zero, jumping_falling.collision_check.up.powerup_brick_hit.right.mush
  la a7, fire_flower.interaction
jumping_falling.collision_check.up.powerup_brick_hit.right.mush:
  addi a0, a0, -8
  mv a2, zero
  li a3, 1 
  call interactions.add
  
  j jumping_falling.collision_check.up.empty_question_block.bounce

jumping_falling.collision_check.up.brick_hit_add_interaction: 
  mv a2, zero
  la a7, brick.interaction
  call interactions.add

  j jumping_falling.collision_check.up.show_and_zero_y_speed

jumping_falling.collision_check.up.brick_break.left:
  li $aux2, 16
  lb $aux3, 0($saux2)
  beqi($aux3, 1, jumping_falling.collision_check.up.brick_break.left.check_right)
  li $aux2, 0
jumping_falling.collision_check.up.brick_break.left.check_right:
  sb $aux2, 0($saux2)

  li $aux2, -16
  lb $aux3, 1($saux2)
  beqi($aux3, 0, jumping_falling.collision_check.up.brick_break.add_interaction)
  beqi($aux3, 1, jumping_falling.collision_check.up.brick_break.left.final)
  li $aux2, 0
jumping_falling.collision_check.up.brick_break.left.final:
  sb $aux2, 1($saux2)
  j jumping_falling.collision_check.up.brick_break.add_interaction

jumping_falling.collision_check.up.brick_break.right:
  li $aux2, -16
  lb $aux3, 0($saux2)
  beqi($aux3, 1, jumping_falling.collision_check.up.brick_break.right.check_left)
  li $aux2, 0
jumping_falling.collision_check.up.brick_break.right.check_left:
  sb $aux2, 0($saux2)

  li $aux2, 16
  lb $aux3, -1($saux2)
  beqi($aux3, 0, jumping_falling.collision_check.up.brick_break.add_interaction)
  beqi($aux3, 1, jumping_falling.collision_check.up.brick_break.right.final)
  li $aux2, 0
jumping_falling.collision_check.up.brick_break.right.final:
  sb $aux2, -1($saux2)

jumping_falling.collision_check.up.brick_break.add_interaction:
  mv a2, zero
  mv a3, zero
  la a7, brick.interaction.break
  call interactions.add
  j jumping_falling.collision_check.up.show_and_zero_y_speed

jumping_falling.collision_check.up.empty_question_block_hit.left:
  addi a0, a0, 8
  j jumping_falling.collision_check.up.empty_question_block.bounce

jumping_falling.collision_check.up.empty_question_block_hit.right:
  addi a0, a0, -8

jumping_falling.collision_check.up.empty_question_block.bounce:
  mv a2, zero
  la a7, question_block.interaction.bounce
  call interactions.add

jumping_falling.collision_check.up.show_and_zero_y_speed:
  mv $saux1, zero
  mv $mario.speed_y, zero
  mv $saux3, $mario.y 

jumping_falling.collision_check.up.show:
  la a0, Sprites.Mario.Jump
  li a1, 2
  lw a2, mario.x
  lw a3, mario.y
  call graphics.clear_image

  mv $mario.y, $saux3
  add $mario.x, $mario.x, $mario.speed_x
  add $mario.y, $mario.y, $mario.speed_y
  
  lw $aux1, mario.direction
  lw a0, mario.sprite.jump
  add a0, a0, $aux1
  li a1, 2
  mv a2, $mario.x
  mv a3, $mario.y
  call graphics.mario.load_image

  lw a0, mario.x
  lw a1, mario.y
  addi a0, a0, -8
  addi a1, a1, -8
  li a2, 48
  li a3, 32
  call graphics.show_area

  set.w($mario.x, mario.x)
  set.w($mario.y, mario.y)
  set.w($saux1, mario.speed_y)

  bne $saux1, zero, jumping_falling.collision_check.horizontal
  j $main.loop

jumping_falling.collision_check.down:
  collision_boxes.get_address.sp($aux1, $mario.x, $mario.y, $mario.speed_x, $mario.speed_y)
  lb $aux1, 32($aux1)
  beqi($aux1, 0, jumping_falling.collision_check.horizontal)
  beqi($aux1, 1, jumping_falling.collision_check.down.collided)
  add $aux1, $mario.y, $mario.speed_y
  andi $aux1, $aux1, 15
  blti($aux1, 2, jumping_falling.collision_check.down.collided)
  j jumping_falling.collision_check.horizontal

jumping_falling.collision_check.down.collided:
  andi $aux1, $mario.y, 15
  slti $aux1, $aux1, 1
  srai $mario.y, $mario.y, 4
  addi $mario.y, $mario.y, 1
  sub $mario.y, $mario.y, $aux1
  slli $mario.y, $mario.y, 4

  la a0, Sprites.Mario.Jump
  li a1, 2
  lw a2, mario.x
  lw a3, mario.y
  call graphics.clear_image

  add $mario.x, $mario.x, $mario.speed_x

  lw $aux1, mario.direction
  lw a0, mario.sprite.jump
  add a0, a0, $aux1
  li a1, 2
  mv a2, $mario.x
  mv a3, $mario.y
  call graphics.mario.load_image

  lw a0, mario.x
  lw a1, mario.y
  addi a0, a0, -8
  addi a1, a1, -8
  li a2, 48
  li a3, 32
  call graphics.show_area

  set.w($mario.x, mario.x)
  set.w($mario.y, mario.y)
  set.w(zero, mario.speed_y)
  j $main.loop
  
jumping_falling.collision_check.horizontal:
  blt $mario.speed_x, zero, jumping_falling.collision_check.left
  blt zero, $mario.speed_x, jumping_falling.collision_check.right
  j jumping_falling.no_collision

jumping_falling.collision_check.left:
  collision_boxes.get_address.sp($aux1, $mario.x, $mario.y, $mario.speed_x, $mario.speed_y)
  lb $aux1, 16($aux1)
  bne $aux1, zero, jumping_falling.collision_check.left.collided
  j jumping_falling.no_collision

jumping_falling.collision_check.left.collided:
  add $mario.x, $mario.x, $mario.speed_x
  addi $mario.x, $mario.x, 8
  srai $mario.x, $mario.x, 4
  slli $mario.x, $mario.x, 4
  addi $mario.x, $mario.x, 8

  la a0, Sprites.Mario.Jump
  li a1, 2
  lw a2, mario.x
  lw a3, mario.y
  call graphics.clear_image

  add $mario.y, $mario.y, $mario.speed_y

  lw $aux1, mario.direction
  lw a0, mario.sprite.jump
  add a0, a0, $aux1
  li a1, 2
  mv a2, $mario.x
  mv a3, $mario.y
  call graphics.mario.load_image

  lw a0, mario.x
  lw a1, mario.y
  addi a0, a0, -8
  addi a1, a1, -8
  li a2, 48
  li a3, 32
  call graphics.show_area

  set.w($mario.x, mario.x)
  set.w($mario.y, mario.y)
  set.w(zero, mario.speed_x)
  j $main.loop

jumping_falling.collision_check.right:
  collision_boxes.get_address.sp($aux1, $mario.x, $mario.y, $mario.speed_x, $mario.speed_y)
  lb $aux1, 16($aux1)
  bne $aux1, zero, jumping_falling.collision_check.right.collided
  j jumping_falling.no_collision

jumping_falling.collision_check.right.collided:
  add $mario.x, $mario.x, $mario.speed_x
  addi $mario.x, $mario.x, 8
  srai $mario.x, $mario.x, 4
  slli $mario.x, $mario.x, 4
  addi $mario.x, $mario.x, -8
  add $mario.y, $mario.y, $mario.speed_y

  la a0, Sprites.Mario.Jump
  li a1, 2
  lw a2, mario.x
  lw a3, mario.y
  call graphics.clear_image


  lw $aux1, mario.direction
  lw a0, mario.sprite.jump
  add a0, a0, $aux1
  li a1, 2
  mv a2, $mario.x
  mv a3, $mario.y
  call graphics.mario.load_image

  lw a0, mario.x
  lw a1, mario.y
  addi a0, a0, -8
  addi a1, a1, -8
  li a2, 48
  li a3, 32
  call graphics.show_area

  set.w($mario.x, mario.x)
  set.w($mario.y, mario.y)
  set.w(zero, mario.speed_x)
  j $main.loop

jumping_falling.no_collision:
  add $mario.x, $mario.x, $mario.speed_x
  add $mario.y, $mario.y, $mario.speed_y
  blt $mario.x, zero, jumping_falling.left_screen_extreme
  bgei($mario.x, 240, jumping_falling.right_screen_extreme)
  j jumping_falling.movement

jumping_falling.left_screen_extreme:
  mv $mario.x, zero
  mv $mario.speed_x, zero
  j jumping_falling.movement

jumping_falling.right_screen_extreme:
  li $mario.x, 240
  mv $mario.speed_x, zero

jumping_falling.movement:
  set.w($mario.x, mario.x)
  set.w($mario.y, mario.y)
  
  la a0, Sprites.Mario.Jump
  li a1, 2
  sub a2, $mario.x, $mario.speed_x
  sub a3, $mario.y, $mario.speed_y
  call graphics.clear_image

  add.a(a0, mario.direction, mario.sprite.jump)
  li a1, 2
  mv a2, $mario.x
  mv a3, $mario.y
  call graphics.mario.load_image

  blt $mario.speed_y, zero, jumping_falling.negative_speed_y
  sub a1, $mario.y, $mario.speed_y
  addi a2, $mario.speed_y, 32
  j jumping_falling.test_speed_x

jumping_falling.negative_speed_y:
  mv a1, $mario.y
  neg a2, $mario.speed_y
  addi a2, a2, 32 

jumping_falling.test_speed_x:
  blt $mario.speed_x, zero, jumping_falling.negative_speed_x
  sub a0, $mario.x, $mario.speed_x
  addi a3, $mario.speed_x, 16
  j jumping_falling.show_graphics

jumping_falling.negative_speed_x:
  mv a0, $mario.x
  neg a3, $mario.speed_x
  addi a3, a3, 16

jumping_falling.show_graphics:
  jal graphics.show_area
  j $main.loop

ground:
  set.w(zero, mario.collided_horizontally)
  lw $mario.speed_x, mario.speed_x
  lw $mario.x, mario.x
  lw $mario.y, mario.y
  bne $mario.speed_x, zero, switch_animation.running

  beqa(mario.animation, mario.animation.stand, update_animation)
  transfer.w(mario.animation.stand, mario.animation)
  set.w(zero, mario.animation_frame)

  la a0, Sprites.Mario.Standing
  li a1, 2
  mv a2, $mario.x
  mv a3, $mario.y
  call graphics.clear_image

  lw a0, mario.sprite.stand
  lw t0, mario.direction
  add a0, a0, t0
  li a1, 2
  mv a2, $mario.x
  mv a3, $mario.y
  call graphics.mario.load_image

  mv a0, $mario.x
  mv a1, $mario.y
  li a2, 32
  li a3, 16
  call graphics.show_area

  j update_animation

switch_animation.running:
  beqa(mario.animation, mario.animation.run, update_animation)
  transfer.w(mario.animation.run, mario.animation)
  set.w(zero, mario.animation_frame)
  
update_animation:
  lw $aux1, mario.animation
  la $aux2, mario.animation_max
  add $aux2, $aux2, $aux1
  lbu $aux2, 0($aux2)
  slli $aux1, $aux1, 6
  la $aux3, mario.animations
  add $aux1, $aux1, $aux3
  lw $aux3, mario.animation_frame
  addi $aux3, $aux3, 1
  blt $aux3, $aux2, update_animation.b
  li $aux3, 0
update_animation.b:
  set.w($aux3, mario.animation_frame)
  srai $aux3, $aux3, 2
  slli $aux3, $aux3, 2
  add $aux1, $aux1, $aux3
  lw $aux1, 0($aux1)
  set.w($aux1, mario.sprite)

after_animation_processing:
read_input:
  mv $saux1, zero
  bnear(keyboard.ready_bit, zero, has_input)
  lw $aux1, no_input_timer
  addi $saux1, $aux1, 1
  mv $aux1, zero
  bgei($saux1, 3, with_input)
has_input:
  lw $aux1, keyboard.last_input
with_input:
  li $saux2, 1
  li $saux3, 8
  beqi($aux1, 'd', go_right)
  beqi($aux1, 'D', go_right.run)
  li $saux3, -7
  beqi($aux1, 'a', go_left)
  beqi($aux1, 'A', go_left.run)
  beqi($aux1, 'k', start_jump)
  beqi($aux1, 'K', start_jump)
  beqi($aux1, ' ', start_jump)
  beqi($aux1, 'j', throw_fireball)
  beqi($aux1, 'J', throw_fireball)
has_no_input:
  lw $aux1, no_input_timer
  addi $aux1, $aux1, 1
  set.w($aux1, no_input_timer)
  blti($aux1, 3, movement.end)

  lw $aux1, mario.speed_x
  beq $aux1, zero, movement.end
  bltz $aux1, negative_speed
  addi $aux1, $aux1, -1
  set.w($aux1, mario.speed_x)
  bne $aux1, zero, go_right.no_speed_change
  j $main.loop
negative_speed:
  addi $aux1, $aux1, 1
  set.w($aux1, mario.speed_x)
  bne $aux1, zero, go_left.no_speed_change
  j $main.loop

start_jump:
  set.i.w(4, no_input_timer)
  set.i.w(-24, mario.speed_y)
  j $main.loop

throw_fireball:
  set.i.w(4, no_input_timer)
  beqar(mario.fire_flower, zero, has_no_input)
  bgeai(fireball.count, 2, has_no_input)
  call throw_fireball.func
  j $main.loop

throw_fireball.func:
  addi sp, sp, -4
  sw ra, 0(sp)
  lw $aux1, fireball.count
  addi $aux1, $aux1, 1
  set.w($aux1, fireball.count)
  lw $aux1, mario.direction
  beq $aux1, zero, throw_fireball.right

throw_fireball.left:
  addi a0, $mario.x, -16
  li a3, -2
  j throw_fireball.add_interaction

throw_fireball.right:
  addi a0, $mario.x, 16
  li a3, 2
  
throw_fireball.add_interaction:
  la a7, fireball.interaction
  lw a1, mario.y
  addi a1, a1, 8
  li a2, 8
  call interactions.add

  set.w(zero, mario.animation)
  set.i.w(8, mario.fire_throw_frame)
  set.i.w(9, mario.animation.stand)
  set.i.w(10, mario.animation.run)
  set.i.w(11, mario.animation.jump)
  la $aux1, Sprites.Mario.ThrowFire
  set.w($aux1, mario.sprite.stand)
  la $aux1, Sprites.Mario.ThrowFireJump
  set.w($aux1, mario.sprite.jump)

  lw ra, 0(sp)
  addi sp, sp, 4
  jr ra

go_right.run:
  li $saux3, 16
go_right:
  set.w($saux1, no_input_timer)
  bge $mario.speed_x, $saux3, go_right.no_speed_change
  addi $mario.speed_x, $mario.speed_x, 1
  set.w($mario.speed_x, mario.speed_x)
  beq $mario.speed_x, zero, movement.end
  bltz $mario.speed_x, go_left.no_speed_change
  
go_right.no_speed_change:
  lw $mario.speed_x, mario.speed_x
  srai $mario.speed_x, $mario.speed_x, 2
  bne $mario.speed_x, zero, go_right.go
  li $mario.speed_x, 1
go_right.go:
  add $mario.x, $mario.x, $mario.speed_x
  blti($mario.x, 240, go_right.allowed)

  la a0, Sprites.Mario.Standing
  li a1, 2
  sub a2, $mario.x, $mario.speed_x
  mv a3, $mario.y
  call graphics.clear_image

  sub a0, $mario.x, $mario.speed_x
  addi a0, a0, -8
  mv a1, $mario.y
  li a2, 40
  li a3, 8
  call graphics.show_area

  li $mario.x, 240
  mv $mario.speed_x, zero

go_right.allowed:
  set.w($mario.x, mario.x)

  la a0, Sprites.Mario.Standing
  li a1, 2
  sub a2, $mario.x, $mario.speed_x
  mv a3, $mario.y
  call graphics.clear_image

  beq $mario.speed_x, zero, go_right.no_direction_change
  slt $aux1, $mario.speed_x, zero 
  set.w($aux1, mario.direction)

go_right.no_direction_change:
  lw $aux1, mario.direction
  lw a0, mario.sprite
  add a0, a0, $aux1
  li a1, 2
  mv a2, $mario.x
  mv a3, $mario.y
  call graphics.mario.load_image

  sub a0, $mario.x, $mario.speed_x
  mv a1, $mario.y
  li a2, 32
  addi a3, $mario.speed_x, 16
  call graphics.show_area

  j $main.loop

go_left.run:
  li $saux3, -15
go_left:
  set.w($saux1, no_input_timer)
  blt $mario.speed_x, $saux3, go_left.no_speed_change
  addi $mario.speed_x, $mario.speed_x, -1
  set.w($mario.speed_x, mario.speed_x)
  srai $mario.speed_x, $mario.speed_x, 2
  beq $mario.speed_x, zero, movement.end
  bgez $mario.speed_x, go_right.no_speed_change

go_left.no_speed_change:
  lw $mario.speed_x, mario.speed_x
  srai $mario.speed_x, $mario.speed_x, 2
  bnei($mario.speed_x, 1, go_left.go)
  blti($mario.speed_x, 0, go_left.go)
  li $mario.speed_x, 1
go_left.go:
  add $mario.x, $mario.x, $mario.speed_x
  bge $mario.x, zero, go_left.allowed

  la a0, Sprites.Mario.Standing
  li a1, 2
  sub a2, $mario.x, $mario.speed_x
  mv a3, $mario.y
  call graphics.clear_image

  sub a0, $mario.x, $mario.speed_x
  addi a0, a0, 16
  mv a1, $mario.y
  li a2, 40
  li a3, 8
  jal graphics.show_area

  mv $mario.x, zero
  mv $mario.speed_x, zero

go_left.allowed:
  set.w($mario.x, mario.x)

  la a0, Sprites.Mario.Standing
  li a1, 2
  sub a2, $mario.x, $mario.speed_x
  mv a3, $mario.y
  call graphics.clear_image

  beq $mario.speed_x, zero, go_right.no_direction_change
  slt $aux1, $mario.speed_x, zero 
  set.w($aux1, mario.direction)
go_left.no_direction_change:
  lw $aux1, mario.direction
  lw a0, mario.sprite
  add a0, a0, $aux1
  li a1, 2
  mv a2, $mario.x
  mv a3, $mario.y 
  call graphics.mario.load_image

  mv a0, $mario.x
  mv a1, $mario.y
  li a2, 32
  neg a3, $mario.speed_x
  addi a3, a3, 16
  call graphics.show_area

movement.end:
  j $main.loop
.end_macro

.macro main.loop($time, $mario.x, $mario.y, $mario.speed_x, $mario.speed_y, $aux1, $aux2, $aux3, $saux1, $saux2, $saux3)
  system.time()
  mv $time, SYSTEM_TIME_RETURN

loop.start:
  system.time()
  sub $aux1, SYSTEM_TIME_RETURN, $time
  blti($aux1, 0,  loop.frame_advanced)
  bgei($aux1, 17, loop.frame_advanced)
  j loop.start

loop.frame_advanced:
  mv $time, SYSTEM_TIME_RETURN
  main.loop.keyboard_check($aux1)
  main.loop.grow($mario.x, $mario.y, $aux1, $aux2, $saux1, loop.start)
  main.loop.fire($mario.x, $mario.y, $aux1, $aux2, $saux1, loop.start)
  main.loop.fire_throw($aux1, $aux2, loop.start)
  main.loop.death_check($mario.x, $mario.y, $mario.speed_y, $aux1, loop.start)
  main.loop.invulnerability($aux1)
  main.loop.shrinking($mario.x, $mario.y, $aux1, $aux2, $saux1, loop.start)

loop.frame_count:
  lw $aux1, frame_count
  addi $aux1, $aux1, 1
  set.w($aux1, frame_count)

  main.loop.interactions($saux1, $aux1, loop.start)
  main.loop.movement($mario.x, $mario.y, $mario.speed_x, $mario.speed_y, $aux1, $aux2, $aux3, $saux1, $saux2, $saux3, loop.start)
.end_macro

.text
main:
  push_sp.1(ra)
  graphics.load_image.i(Sprites.sky_bg, 0, 0, 0)
  graphics.load_image.i(Sprites.Mario.Standing, 2, 120, 192)
  main.load_ground(s0, s1, s2, s3, s4, t0)
  main.load_bricks(s0, s1, s2, s3, s4, s5, s6, s7, t0)

  call graphics.show

  main.loop(s0, s1, s2, s3, s4, t0, t1, t2, s6, s7, s8)
  pull_sp.1(ra)
  jr ra

.data
mario.x: .word 120
mario.y: .word 192
mario.speed_x: .word 0
mario.speed_y: .word 0
mario.direction: .word 0
mario.big: .word 0
mario.fire_flower: .word 0
mario.sprite: .word Sprites.Mario.Standing
mario.animation: .word 0
mario.animations:
  .word Sprites.Mario.Standing 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 
  .word Sprites.Mario.Run1 Sprites.Mario.Run2 Sprites.Mario.Run3 0 0 0 0 0 0 0 0 0 0 0 0 0
  .word Sprites.Mario.StandingSuper 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 
  .word Sprites.Mario.RunSuper1 Sprites.Mario.RunSuper2 Sprites.Mario.RunSuper3 0 0 0 0 0 0 0 0 0 0 0 0 0
  .word Sprites.Mario.Jump 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 
  .word Sprites.Mario.JumpSuper 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  .word Sprites.Mario.StandingFire 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 
  .word Sprites.Mario.RunFire1 Sprites.Mario.RunFire2 Sprites.Mario.RunFire3 0 0 0 0 0 0 0 0 0 0 0 0 0
  .word Sprites.Mario.JumpFire 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 
  .word Sprites.Mario.ThrowFire 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 
  .word Sprites.Mario.ThrowFire Sprites.Mario.ThrowFire2 Sprites.Mario.ThrowFire3 0 0 0 0 0 0 0 0 0 0 0 0 0
  .word Sprites.Mario.ThrowFireJump 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 
mario.animation_max: .byte 4 12 4 12 4 4 4 12 4 4 12 4
mario.animation_frame: .word 0
mario.animation.stand: .word 0
mario.animation.run: .word 1
mario.animation.jump: .word 4
mario.sprite.stand: .word Sprites.Mario.Standing
mario.sprite.jump: .word Sprites.Mario.Jump
mario.grow_frame: .word 0
mario.fire_throw_frame: .word 0
mario.shrink_frame: .word 0
mario.grow_animation:
  .word Sprites.Mario.Standing
  .word Sprites.Mario.StandingSuper
  .word Sprites.Mario.Growth
  .word Sprites.Mario.Standing
  .word Sprites.Mario.StandingSuper
  .word Sprites.Mario.Growth
  .word Sprites.Mario.Standing
  .word Sprites.Mario.Growth
  .word Sprites.Mario.Standing
  .word Sprites.Mario.Growth
  .word Sprites.Mario.Standing

mario.shrink_animation:
  .word Sprites.Mario.Standing
  .word Sprites.Mario.Growth
  .word Sprites.Mario.Standing
  .word Sprites.Mario.Growth
  .word Sprites.Mario.Standing
  .word Sprites.Mario.Growth
  .word Sprites.Mario.StandingSuper
  .word Sprites.Mario.Standing
  .word Sprites.Mario.StandingSuper
  .word Sprites.Mario.Growth
  .word Sprites.Mario.Standing

mario.flash_animation:
  .word Sprites.Mario.Star.Palette2.JumpSuper
  .word Sprites.Mario.Star.Palette1.JumpSuper
  .word Sprites.Mario.Star.Palette3.JumpSuper
  .word Sprites.Mario.Star.Palette2.JumpSuper
  .word Sprites.Mario.Star.Palette1.JumpSuper
  .word Sprites.Mario.Star.Palette3.JumpSuper
  .word Sprites.Mario.Star.Palette2.JumpSuper
  .word Sprites.Mario.Star.Palette1.JumpSuper
  .word Sprites.Mario.Star.Palette3.JumpSuper
  .word Sprites.Mario.Star.Palette2.JumpSuper
  .word Sprites.Mario.Star.Palette1.JumpSuper

mario.collided_horizontally: .word 0
mario.invulnerability: .word 0
mario.last_sprite: .word Sprites.Mario.Standing
mario.death_frame: .word 0

collision_boxes: .space 256
bricks: .space 512
no_input_timer: .word 0
frame_count: .word 0
return_to_loop_start: .word 0
keyboard.ready_bit: .word 0
keyboard.last_input: .word 0

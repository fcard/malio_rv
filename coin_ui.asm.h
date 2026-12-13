.data
coins: .word 0
coins_prev: .word -1
number_sprites:
  .word Sprites.Font.0
  .word Sprites.Font.1
  .word Sprites.Font.2
  .word Sprites.Font.3
  .word Sprites.Font.4
  .word Sprites.Font.5
  .word Sprites.Font.6
  .word Sprites.Font.7
  .word Sprites.Font.8
  .word Sprites.Font.9

.text
coin_ui.interaction:
  addi sp, sp, -20
  sw ra, 0(sp)
  sw s0, 4(sp)
  sw s1, 8(sp)
  sw s2, 12(sp)
  sw s3, 16(sp)

  mv s0, a0
  mv s1, a1
  mv s2, a7

  lw t0, coins
  lw t1, coins_prev

  li s3, 8
  beq t0, t1, coin_ui.interaction.continue
  addi sp, sp, -4
  sw s4, 0(sp)
  
  set.w t0, coins_prev

  li t1, 10
  div t2, t0, t1
  rem t1, t0, t1
  slli t0, t2, 2
  slli t1, t1, 2

  la t2, number_sprites
  add s3, t0, t2
  add s4, t1, t2
  lw s3, 0(s3)
  lw s4, 0(s4)

  mv a0, s3
  li a1, 3
  addi a2, s0, 24
  mv a3, s1
  jal graphics.clear_image

  mv a0, s3
  li a1, 3
  addi a2, s0, 24
  mv a3, s1
  jal graphics.load_image

  mv a0, s4
  li a1, 3
  addi a2, s0, 32
  mv a3, s1
  jal graphics.clear_image

  mv a0, s4
  li a1, 3
  addi a2, s0, 32
  mv a3, s1
  jal graphics.load_image
  
  li s3, 40
  lw s4, 0(sp)
  addi sp, sp, 4

coin_ui.interaction.continue:
  lw t0, frame_count
  li t1, 48
  rem t0, t0, t1

  blti t0, 12, coin_ui.interaction.frame1
  blti t0, 24, coin_ui.interaction.frame2
  blti t0, 36, coin_ui.interaction.frame3
  la a0, Sprites.Font._coin2
  j coin_ui.interaction.show

coin_ui.interaction.frame1:
  la a0, Sprites.Font._coin1
  j coin_ui.interaction.show

coin_ui.interaction.frame2:
  la a0, Sprites.Font._coin2
  j coin_ui.interaction.show

coin_ui.interaction.frame3:
  la a0, Sprites.Font._coin3

coin_ui.interaction.show:
  li a1, 3
  mv a2, s0
  mv a3, s1
  jal graphics.load_image

  la a0, Sprites.Font._cross
  li a1, 3
  addi a2, s0, 12
  mv a3, s1
  jal graphics.load_image

  mv a0, s0
  mv a1, s1
  li a2, 8
  mv a3, s3
  jal graphics.show_area

coin_ui.interaction.return:
  lw ra, 0(sp)
  lw s0, 4(sp)
  lw s1, 8(sp)
  lw s2, 12(sp)
  lw s3, 16(sp)
  addi sp, sp, 20
  jr ra



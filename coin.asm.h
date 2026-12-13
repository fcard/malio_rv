.text
coin.interaction.animate:
  addi sp, sp, -20
  sw ra, 0(sp)
  sw s0, 4(sp)
  sw s1, 8(sp)
  sw s2, 12(sp)
  sw s3, 16(sp)

  mv s0, a0
  mv s1, a1
  mv s2, a7
  mv s3, a2

  lw t0, mario.x
  lw t1, mario.y
  addi t1, t1, 16
  sub t0, s0, t0
  sub t1, s1, t1
  mul t0, t0, t0
  mul t1, t1, t1
  add t0, t0, t1
  bgei t0, 256,  coin.interaction.animate.continue

  inc.a(coins)

  la a0, Sprites.PowerUps.coinb1
  li a1, 1
  mv a2, s0
  mv a3, s1
  jal graphics.clear_image

  mv a0, s0
  mv a1, s1
  li a2, 16
  li a3, 16
  jal graphics.show_area

  mv a0, s2
  jal interactions.remove
  j coin.interaction.animate.return

coin.interaction.animate.continue:
  remai t0, frame_count, 48

  blti t0, 12, coin.interaction.animate.frame1
  blti t0, 24, coin.interaction.animate.frame2
  blti t0, 36, coin.interaction.animate.frame3
  la a0, Sprites.PowerUps.coinb2
  j coin.interaction.animate.show

coin.interaction.animate.frame1:
  la a0, Sprites.PowerUps.coinb1
  j coin.interaction.animate.show

coin.interaction.animate.frame2:
  la a0, Sprites.PowerUps.coinb2
  j coin.interaction.animate.show

coin.interaction.animate.frame3:
  la a0, Sprites.PowerUps.coinb3

coin.interaction.animate.show:
  beq s3, a0, coin.interaction.animate.return
  sw a0, 12(s2)
  li a1, 1
  mv a2, s0
  mv a3, s1
  jal graphics.load_image

  mv a0, s0
  mv a1, s1
  li a2, 16
  li a3, 12
  jal graphics.show_area

coin.interaction.animate.return:
  lw ra, 0(sp)
  lw s0, 4(sp)
  lw s1, 8(sp)
  lw s2, 12(sp)
  lw s3, 16(sp)
  addi sp, sp, 20
  jr ra

coin.interaction.bounce:
  addi sp, sp, -24
  sw ra, 0(sp)
  sw s0, 4(sp)
  sw s1, 8(sp)
  sw s2, 12(sp)
  sw s3, 16(sp)
  sw s4, 20(sp)

  mv s0, a0
  mv s1, a1
  mv s2, a7 
  mv s3, a2

  addi s3, s3, 2
  sw s3, 12(s2)
  srai s3, s3, 3
  add s1, s1, s3
  sw s1, 8(s2)
  blti s3, 5, coin.interaction.bounce.continue

  mv a0, s2
  jal interactions.remove

  la a0, Sprites.PowerUps.coin1
  li a1, 2
  mv a2, s0
  sub a3, s1, s3
  jal graphics.clear_image

  mv a0, s0
  addi a1, s1, -5
  li a2, 28
  li a3, 16
  jal graphics.show_area

  j coin.interaction.bounce.return
  

coin.interaction.bounce.continue:
  lw t0, frame_count
  andi t0, t0, 31

  blti t0, 8, coin.interaction.bounce.frame1
  blti t0, 16, coin.interaction.bounce.frame2
  blti t0, 24, coin.interaction.bounce.frame3
  la a0, Sprites.PowerUps.coin4
  j coin.interaction.bounce.show

coin.interaction.bounce.frame1:
  la a0, Sprites.PowerUps.coin1
  j coin.interaction.bounce.show

coin.interaction.bounce.frame2:
  la a0, Sprites.PowerUps.coin2
  j coin.interaction.bounce.show

coin.interaction.bounce.frame3:
  la a0, Sprites.PowerUps.coin3

coin.interaction.bounce.show:
  mv s4, a0
  li a1, 2
  mv a2, s0
  sub a3, s1, s3
  jal graphics.clear_image

  mv a0, s4
  li a1, 2
  mv a2, s0
  mv a3, s1
  jal graphics.load_image

  mv a0, s0
  addi a1, s1, -5
  li a2, 28
  li a3, 16
  jal graphics.show_area

coin.interaction.bounce.return:
  lw ra, 0(sp)
  lw s0, 4(sp)
  lw s1, 8(sp)
  lw s2, 12(sp)
  lw s3, 16(sp)
  lw s4, 20(sp)
  addi sp, sp, 24
  jr ra


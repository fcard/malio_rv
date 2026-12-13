using PNGFiles

function rgba2int(rgba)
  local r, g, b, a
  r = floor(Int, 255*rgba.r)
  g = floor(Int, 255*rgba.g)
  b = floor(Int, 255*rgba.b)
  if isdefined(rgba, :alpha)
    a = floor(Int, 255*rgba.alpha)
  else
    a = 255
  end
  return (a << 24) | (r << 16) | (g << 8) | b
end

function gen_sprite(filename, dst)
  img = PNGFiles.load(filename)
  sym = replace(replace(filename, r".png$"=>""), "/"=>".")
  palette = Dict()
  color_number = 0
  height, width = size(img)
  for i in 1:height
    for j in 1:width
      rgba = rgba2int(img[i,j])
      if ((rgba & 0xff000000) != 0) && !(rgba in keys(palette))
        color_number += 1
        palette[rgba] = color_number
      end
    end
  end
  palette_vector = [0 for i in 1:8]
  for (rgba, i) in palette
    palette_vector[i] = rgba
  end

  open(dst, "w") do dstfile
    println(dstfile, "$sym:")
    println(dstfile, "  .word $height $width")
    print(dstfile, "  .word ")
    for rgba in palette_vector
      print(dstfile, " 0x$(bytes2hex(UInt8[reverse(digits(rgba, base=256, pad=4))...]))")
    end
    print(dstfile, "\n")
    for i in 1:height
      print(dstfile, "  .byte")
      for j in 1:width
        if !isdefined(img[i,j], :alpha) || img[i,j].alpha != 0.0
          print(dstfile, " $(palette[rgba2int(img[i,j])])")
        else
          print(dstfile, " 0")
        end
      end
      print(dstfile, "\n")
    end
    print(dstfile, "\n\n")
    if (width*height) % 4 != 0
      println(dstfile, ".align 4")
    end
  end
end

mkpath("SpritesBin")

open("include_sprites.asm.h", "w") do incfile
  println(incfile, "#ifndef SPRITES_BIN_INCLUDE_H")
  println(incfile, "#define SPRITES_BIN_INCLUDE_H")
  for (path, _, files) in walkdir("Sprites")
    dstpath = replace(path, r"^Sprites"=>"SpritesBin")
    mkpath(dstpath)
    for filename in files
      dst = "$dstpath/$(replace(basename(filename), r".png$"=>".asm.h"))"
      gen_sprite("$path/$filename", dst)
      println(incfile, "#include \"$dst\"")
    end
  end
  println(incfile, "#endif")
end


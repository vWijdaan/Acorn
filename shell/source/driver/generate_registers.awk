# Derives the C++ register map from the structs and indexes in application_register_package.sv

BEGIN {
  print "#pragma once\n\n#include \"driver.hpp\"\n"
}

{
  gsub(/;/, "")
}

/typedef struct packed/ {
  bit   = 32
  count = 0
}

# The first field in a packed struct is the most significant
$1 == "logic" {
  width        = $2 ~ /^\[/ ? substr($2, 2) + 1 : 1
  bit         -= width
  names[count] = toupper($NF)
  masks[count] = sprintf("{0x%08xu};", (2 ^ width - 1) * 2 ^ bit)
  count++
}

/_register_t$/ {
  register = toupper($2)
  sub(/_REGISTER_T/, "", register)
  for (i = 0; i < count; i++) {
    print "inline constexpr Mask " register "_" names[i] masks[i]
  }
}

/_INDEX = 32'h/ {
  sub(/_INDEX/, "", $4)
  gsub(/32'h|_/, "", $6)
  print "inline constexpr Register " $4 "{0x" $6 "};\n"
}

#include "allswap/address_validator.hpp"
#include <cassert>

int main() {
  assert(allswap::validate_address("0x71C7656EC7ab88b098defB751B7401B5f6d8976F", "eth").valid);
  assert(!allswap::validate_address("0x1234", "eth").valid);
  assert(allswap::validate_address("bc1qw508d6qejxtdg4y5r3zarvary0c5xw7kv8f3t4", "btc").valid);
  assert(allswap::validate_address("11111111111111111111111111111111", "sol").valid);
  auto xrp = allswap::validate_address("rHb9CJAWyB4rj91VRWn96DkukG4bwdtyTh", "xrp");
  assert(xrp.valid && xrp.requires_memo);
  assert(allswap::validate_address("cosmos1fl48vsnmsdzcv85q5d2q4z5ajdha8yu34mf0eh", "atom").valid);
  return 0;
}

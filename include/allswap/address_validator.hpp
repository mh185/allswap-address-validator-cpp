#pragma once

#include <algorithm>
#include <cctype>
#include <string>
#include <string_view>

namespace allswap {

struct ValidationResult {
  bool valid = false;
  bool requires_memo = false;
  std::string chain;
  std::string reason;
};

inline bool is_hex(std::string_view s) {
  return !s.empty() && std::all_of(s.begin(), s.end(), [](unsigned char c) {
    return std::isxdigit(c) != 0;
  });
}

inline bool is_base58(std::string_view s) {
  static constexpr std::string_view kAlphabet =
      "123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz";
  return !s.empty() && std::all_of(s.begin(), s.end(), [](char c) {
    return kAlphabet.find(c) != std::string_view::npos;
  });
}

inline bool is_bech32_body(std::string_view s) {
  static constexpr std::string_view kCharset = "qpzry9x8gf2tvdw0s3jn54khce6mua7l";
  return !s.empty() && std::all_of(s.begin(), s.end(), [](char c) {
    return kCharset.find(static_cast<char>(std::tolower(static_cast<unsigned char>(c)))) !=
           std::string_view::npos;
  });
}

inline bool chain_requires_memo(std::string_view chain) {
  return chain == "xrp" || chain == "xlm" || chain == "ton" || chain == "eos" ||
         chain == "atom" || chain == "osmo" || chain == "tia" || chain == "hbar";
}

inline ValidationResult validate_address(std::string_view address, std::string_view chain) {
  const bool memo = chain_requires_memo(chain);
  if (address.empty()) {
    return {false, memo, std::string(chain), "empty address"};
  }

  if (chain == "eth" || chain == "arb" || chain == "op" || chain == "base" ||
      chain == "bsc" || chain == "matic" || chain == "avax" || chain == "mnt") {
    if (address.size() == 42 && address.substr(0, 2) == "0x" && is_hex(address.substr(2))) {
      return {true, false, std::string(chain), "valid EVM hex address"};
    }
    return {false, false, std::string(chain), "invalid EVM address format"};
  }

  if (chain == "btc") {
    if ((address.rfind("bc1q", 0) == 0 || address.rfind("bc1p", 0) == 0) &&
        address.size() >= 42 && address.size() <= 62 && is_bech32_body(address.substr(4))) {
      return {true, false, "btc", "valid Bitcoin Bech32/Bech32m address"};
    }
    if ((address[0] == '1' || address[0] == '3') && address.size() >= 26 &&
        address.size() <= 35 && is_base58(address)) {
      return {true, false, "btc", "valid Bitcoin Base58 address"};
    }
    return {false, false, "btc", "invalid Bitcoin address"};
  }

  if (chain == "sol") {
    if (address.size() >= 32 && address.size() <= 44 && is_base58(address)) {
      return {true, false, "sol", "valid Solana Base58 address"};
    }
    return {false, false, "sol", "invalid Solana address"};
  }

  if (chain == "trx") {
    if (address[0] == 'T' && address.size() == 34 && is_base58(address)) {
      return {true, false, "trx", "valid TRON Base58Check address"};
    }
    return {false, false, "trx", "invalid TRON address"};
  }

  if (chain == "xrp") {
    if (address[0] == 'r' && address.size() >= 25 && address.size() <= 35 && is_base58(address)) {
      return {true, true, "xrp", "valid XRP address (Destination Tag recommended)"};
    }
    return {false, true, "xrp", "invalid XRP address"};
  }

  if (chain == "sui" || chain == "apt") {
    if (address.size() == 66 && address.substr(0, 2) == "0x" && is_hex(address.substr(2))) {
      return {true, false, std::string(chain), "valid 32-byte Move hex address"};
    }
    return {false, false, std::string(chain), "invalid Move hex address"};
  }

  if (chain == "atom" || chain == "osmo" || chain == "tia") {
    std::string prefix = std::string(chain == "atom" ? "cosmos" : (chain == "osmo" ? "osmo" : "celestia")) + "1";
    if (address.rfind(prefix, 0) == 0 && address.size() >= prefix.size() + 38 &&
        is_bech32_body(address.substr(prefix.size()))) {
      return {true, true, std::string(chain), "valid Cosmos Bech32 address (Memo recommended)"};
    }
    return {false, true, std::string(chain), "invalid Cosmos Bech32 address"};
  }

  return {false, memo, std::string(chain), "unsupported chain"};
}

}  // namespace allswap

#pragma once
#include <string>
#include <unordered_map>
#include <map>

using u256 = unsigned long long;
using Address = std::string;

class MockERC20 {
public:
    MockERC20(const std::string& name_, const std::string& symbol_, unsigned decimals_);
    void mint(const Address& to, u256 amount);
    bool transfer(const Address& from, const Address& to, u256 amount);
    bool transferFrom(const Address& spender, const Address& from, const Address& to, u256 amount);
    void approve(const Address& owner, const Address& spender, u256 amount);
    u256 balanceOf(const Address& who) const;
    u256 allowance(const Address& owner, const Address& spender) const;

    std::string name, symbol;
    unsigned decimals;
    u256 totalSupply{0};

private:
    std::unordered_map<Address, u256> balances;
    std::map<std::pair<Address, Address>, u256> allowances;
};

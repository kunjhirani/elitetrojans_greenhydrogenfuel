#include "../backend/subsidy_contract.h"
#include "../backend/mock_token.h"
#include "../shared/utils.h"
#include <iostream>

int main() {
    MockERC20 token("Demo Stable", "DST", 18);
    Address deployer = "admin_wallet";
    Address oracleManager = "oracle_mgr";
    SubsidyContract contract(token, deployer, oracleManager);

    token.mint(deployer, 1'000'000ULL * 1'000'000'000'000'000'000ULL);

    std::cout << "Welcome to GreenHydrogen CLI\n";
    std::cout << "1. Register Project\n2. Fund Project\n3. Submit IoT Report\n4. Verify & Pay\n> ";

    int choice;
    std::cin >> choice;

    if (choice == 1) {
        std::string producer, cid;
        u256 subsidy;
        std::cout << "Enter producer address: "; std::cin >> producer;
        std::cout << "Enter metadata CID: "; std::cin >> cid;
        std::cout << "Enter subsidy per kg (in smallest units): "; std::cin >> subsidy;
        u256 pid = contract.registerProject(deployer, producer, cid, subsidy);
        std::cout << "Project registered with ID: " << pid << "\n";
    }

    // Additional choices can be added similarly
}

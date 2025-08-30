#pragma once
#include "mock_token.h"
#include "utils.h"
#include <optional>
#include <unordered_map>
#include <string>

class SubsidyContract {
public:
    enum class ProjectState { Registered=0, Active=1, Verified=2, Paid=3, Rejected=4 };

    struct Project {
        u256 id;
        Address producer;
        std::string metadataCID;
        u256 cumulativeKg;
        ProjectState state;
        u256 subsidyPerKg;
        u256 reservedFunds;
    };

    SubsidyContract(MockERC20& token_, Address owner_, Address oracleManager_);
    u256 registerProject(const Address& caller, const Address& producer, const std::string& metadataCID, u256 subsidyPerKg);
    void fundProject(const Address& caller, u256 projectId, u256 amount);
    void addTrustedOracle(const Address& caller, const std::string& oracleName, const std::string& secret);
    void removeTrustedOracle(const Address& caller, const std::string& oracleName);
    void submitIoTReport(const Address& caller, u256 projectId, u256 kgReported, uint64_t timestamp, const std::string& signature);
    void verifyAndPay(const Address& caller, u256 projectId);
    void setOracleManager(const Address& caller, const Address& newManager);
    void pause(const Address& caller);
    void unpause(const Address& caller);
    void emergencyWithdraw(const Address& caller, const Address& to, u256 amount);

    std::optional<Project> getProject(u256 id) const;
    Address contractAddress() const;
    Address ownerAddress() const;
    Address oracleManagerAddress() const;
    bool isPaused() const;

private:
    MockERC20& token;
    Address owner, oracleManager;
    bool paused;
    u256 nextProjectId;
    std::unordered_map<u256, Project> projects;
    std::unordered_map<std::string, std::string> trustedOracles;

    void requireOwner(const Address& caller) const;
    void requireOracleManagerOrOwner(const Address& caller) const;
    void requireNotPaused() const;
    std::string canonicalPayload(u256 projectId, u256 kgReported, uint64_t timestamp) const;
    std::string chainId() const;
    std::optional<std::string> simulateVerify(const std::string& payload, const std::string& signature) const;
};

// This is the submodule
extern version = "1.0.4-stable";

extern getStatus = () => {
    return "Submodule Active";
};

// We must tell Tlist what to give back when imported
module.exports = { version, getStatus };
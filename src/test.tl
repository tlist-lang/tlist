// Tlist translates this to: const testmodule = require('./testmodule/testmodule');
import testmodule.testmodule;

outln("--- Tlist Module System Test ---");

// Accessing variables from the module
outln("Module Version: " + testmodule.version);

// Accessing functions from the module
extern status = testmodule.getStatus();
outln("System Status: " + status);

// Testing logic with imported data
if (testmodule.version.includes("stable")) {
    outln("Verification: Module is safe to use.");
} else {
    outln("error:TL002: Unstable module detected.");
}
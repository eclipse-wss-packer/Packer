# CogPacker

CogPacker compresses wheel speed sensor timestamps for transmission over a vehicle data bus within a fixed bandwidth. This
repository is the first publication of the CogPacker module exported from NIRA Dynamics’ internal Git repository. Updates and
improvements will follow.

## Repository contents

| Location | Contents |
| --- | --- |
| [Core](CogPacker/Core/) | C implementation of timestamp compression and message packing, public headers, and unit tests. |
| [Config](CogPacker/Config/) | Shared bus format definitions and generated timer configuration for the input and output timestamps. |
| [Integration layer](CogPacker/IntegrationLayer/) | Example AUTOSAR software component that reads wheel speed signals and sends packed messages, XCP measurement code, and unit tests. |
| [External RTE headers](CogPacker/IntegrationLayer/RTE_External/) | Placeholder AUTOSAR runtime environment (RTE) interfaces and helper headers. Integrators supply their platform's RTE headers and implementation. |

The packer and receiver must agree on the bus message format parameters in [CogOnBusDefines.h](CogPacker/Config/CogOnBusDefines.h).
The header uses the message size and timing settings in [CogPackerDefines.h](CogPacker/Core/inc/CogPackerDefines.h).

## First publication status

- Detailed documentation is still to come.
- The unit test sources are included, but building and running them requires unpublished ND4 build infrastructure. This includes
  NIRA's Bazel rules for generating CMock mocks and Unity test runners, and NIRA's RTE emulator.
- Some names, conventions and file structure carry over from ND4, including `ND_*` macros and references to NIRA Dynamics NDSuite.

## Notes on the ND4 export

- NIRA's build system generates the `_auto` files, including the timer configuration, signal mappings, and XCP measurement code.
  The generated files are included here.

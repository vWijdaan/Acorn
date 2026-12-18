// ============================================================
// Application Registers
// ============================================================
//
// This file defines the complete CSR contract between hardware and software
//
// Rules:
//   - Indexes are defined once and are authoritative
//   - Fields must not overlap
//   - The C++ register map is generated from these structs and indexes
//
// ============================================================

package application_register_package;

// ------------------------------------------------------------
// CONTROL Register
// ------------------------------------------------------------

  typedef struct packed {
    logic [27:0] reserved;
    logic [1:0]  mode;
    logic        reset;
    logic        start;
  } control_register_t;

  localparam logic [31:0] CONTROL_INDEX = 32'h0000_0000;

// ------------------------------------------------------------
// STATUS Register
// ------------------------------------------------------------

  typedef struct packed {
    logic [28:0] reserved;
    logic        error;
    logic        done;
    logic        busy;
  } status_register_t;

  localparam logic [31:0] STATUS_INDEX = 32'h0000_0001;

endpackage

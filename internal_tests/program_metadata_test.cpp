#include "drambender/api/program/instruction.h"
#include "drambender/api/program/program.h"

#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

DRAMBender::Inst read_inst() {
  return DRAMBender::SMC_READ(0, 0, 0, 0, 0, 0);
}

void add_reads(DRAMBender::Program& program, int count) {
  for (int i = 0; i < count; ++i) {
    program.add_inst(read_inst(),
                     DRAMBender::SMC_NOP(),
                     DRAMBender::SMC_NOP(),
                     DRAMBender::SMC_NOP());
  }
}

bool expect_conclude_ok(const std::string& name, DRAMBender::Program program) {
  try {
    (void)program.conclude();
    return true;
  } catch (const std::exception& error) {
    std::cerr << name << " unexpectedly failed: " << error.what() << '\n';
    return false;
  }
}

bool expect_conclude_invalid(const std::string& name,
                             DRAMBender::Program program) {
  try {
    (void)program.conclude();
  } catch (const std::invalid_argument&) {
    return true;
  } catch (const std::exception& error) {
    std::cerr << name << " threw the wrong exception: " << error.what()
              << '\n';
    return false;
  }

  std::cerr << name << " unexpectedly succeeded\n";
  return false;
}

bool expect_read_count(const std::string& name,
                       DRAMBender::Program program,
                       int read_count) {
  const DRAMBender::FinalProgram final_program = program.conclude();
  if (final_program.instructions().front() == DRAMBender::SMC_INFO(read_count)) {
    return true;
  }

  std::cerr << name << " does not announce " << read_count << " READ(s)\n";
  return false;
}

}  // namespace

int main() {
  bool ok = true;

  {
    DRAMBender::Program program;
    add_reads(program, 1023);
    ok &= expect_conclude_ok("1023-read segment", std::move(program));
  }

  {
    DRAMBender::Program program;
    add_reads(program, 1024);
    ok &= expect_conclude_invalid("1024-read segment", std::move(program));
  }

  {
    DRAMBender::Program program;
    program.add_label("READ_LOOP");
    add_reads(program, 8);
    program.add_branch(DRAMBender::Program::BR_TYPE::BL, 1, 2, "READ_LOOP");
    ok &= expect_conclude_ok("looped read segment", std::move(program));
  }

  {
    DRAMBender::Program program;
    add_reads(program, 1);
    program.add_inst(DRAMBender::SMC_SLEEP(0x9002));
    ok &= expect_read_count("SLEEP with the READ code in slot 0", std::move(program), 1);
  }

  {
    DRAMBender::Program program;
    add_reads(program, 1);
    program.add_inst(DRAMBender::SMC_SLEEP(0x90000002));
    ok &= expect_read_count("SLEEP with the READ code in slot 1", std::move(program), 1);
  }

  return ok ? 0 : 1;
}

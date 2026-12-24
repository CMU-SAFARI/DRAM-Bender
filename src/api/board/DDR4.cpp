#include "drambender/api/board/DDR4.h"

#include <utility>

namespace DRAMBender {

DDR4::DDR4(std::string pci_bdf, int xdma_channel, HostInterface host_interface)
    : DDR4(std::move(pci_bdf), xdma_channel, host_interface,
           get_board_config(BoardType::U200)) {}

DDR4::DDR4(std::string pci_bdf, int xdma_channel, HostInterface host_interface,
           const BoardConfig& board_config)
    : DDR4(create_host_interface(host_interface, pci_bdf, xdma_channel), board_config) {
  reportOpen_(pci_bdf, xdma_channel, host_interface);
}

DDR4::DDR4(std::unique_ptr<IHostInterface> host_interface, const BoardConfig& board_config)
    : IBoard(std::move(host_interface), board_config) {}

}  // namespace DRAMBender

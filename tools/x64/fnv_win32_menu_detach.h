#pragma once

// PC 011D8909. True while the interface owns tile deletion; nested list
// cleanup releases its entries but must leave the tiles to that outer owner.
namespace FnvInterface {
extern bool allowDetach;
}

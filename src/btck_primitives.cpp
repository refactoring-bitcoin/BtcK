#include <btck/primitives.hpp>

#include <primitives/transaction.h>

#include <streams.h>

namespace btck {

struct Transaction::Implementation {
  CTransaction tx;
};

auto parse_transaction(std::span<std::byte const> raw)
{
  auto stream = DataStream{raw};
  return CTransaction{deserialize, TX_WITH_WITNESS, stream};
}

Transaction::Transaction(std::span<std::byte const> raw)
  : pimpl{std::make_shared<Implementation>(parse_transaction(raw))}
{}

}  // namespace btck

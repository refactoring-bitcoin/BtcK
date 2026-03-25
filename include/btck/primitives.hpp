#pragma once

#include <beman/any_view/any_view.hpp>
#include <functional>
#include <span>

namespace btck {

using WriteBytes = std::function<int(std::span<std::byte const>)>;

struct Txid : std::array<std::byte, 32> {};

struct BlockHash : std::array<std::byte, 32> {};

struct OutPoint {
  Txid hash() const;
  uint32_t index() const;
};

struct TxIn {
  OutPoint prevout() const;
};

struct TxOut {
  TxOut() = default;
  TxOut(int64_t amount, std::span<std::byte const> script);

  int64_t amount() const;
  std::span<std::byte const> script() const;
};

class Transaction
{
public:
  using inputs_type = beman::any_view::any_view<
    btck::TxIn,
    beman::any_view::any_view_options::random_access |
      beman::any_view::any_view_options::sized,
    btck::TxIn>;
  using outputs_type = beman::any_view::any_view<
    btck::TxOut,
    beman::any_view::any_view_options::random_access |
      beman::any_view::any_view_options::sized,
    btck::TxOut>;

  Transaction(std::span<std::byte const> raw);

  Txid hash() const;
  inputs_type inputs() const;
  outputs_type outputs() const;

  int to_bytes(WriteBytes writer) const;

private:
  struct Implementation;
  std::shared_ptr<Implementation const> pimpl;
};

struct Block {
  using transactions_type = beman::any_view::any_view<
    btck::Transaction,
    beman::any_view::any_view_options::random_access |
      beman::any_view::any_view_options::sized,
    btck::Transaction>;

  Block(std::span<std::byte const> raw);

  BlockHash hash() const;
  transactions_type transactions() const;

  int to_bytes(WriteBytes writer) const;
};

}  // namespace btck

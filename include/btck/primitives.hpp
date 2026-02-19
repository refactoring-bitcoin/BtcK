#pragma once

#include <beman/any_view/any_view.hpp>
#include <functional>
#include <ranges>
#include <span>

namespace btck {

using WriteBytes = std::function<int(std::span<std::byte const>)>;

template <class T> struct Range {};

struct Txid : std::array<std::byte, 32> {};

struct BlockHash : std::array<std::byte, 32> {};

struct TransactionOutPoint {
  uint32_t index() const;
  Txid txid() const;
};

struct TransactionInput {
  TransactionOutPoint out_point() const;
};

struct ScriptPubkey {
  ScriptPubkey(std::span<std::byte const> raw);

  int to_bytes(WriteBytes writer) const;
};

struct TransactionOutput {
  TransactionOutput() = default;
  TransactionOutput(ScriptPubkey script_pubkey, int64_t amount);

  ScriptPubkey script_pubkey() const;
  int64_t amount() const;
};

class Transaction
{
public:
  using outputs_type = beman::any_view::any_view<
    btck::TransactionOutput,
    beman::any_view::any_view_options::random_access |
      beman::any_view::any_view_options::sized,
    btck::TransactionOutput>;

  Transaction(std::span<std::byte const> raw);

  Txid id() const;
  Range<TransactionInput> inputs() const;
  outputs_type outputs() const;

  int to_bytes(WriteBytes writer) const;

private:
  struct Implementation;
  std::shared_ptr<Implementation const> pimpl;
};

struct Block {
  Block(std::span<std::byte const> raw);

  BlockHash hash() const;
  Range<Transaction> transactions() const;

  int to_bytes(WriteBytes writer) const;
};

}  // namespace btck

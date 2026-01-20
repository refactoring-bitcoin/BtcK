// Copyright (c) 2024-present The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <cstddef>
#include <cstdint>
#include <span>


/** Current sync state passed to tip changed callbacks. */
typedef uint8_t SynchronizationState;
#define SynchronizationState_INIT_REINDEX ((SynchronizationState)(0))
#define SynchronizationState_INIT_DOWNLOAD ((SynchronizationState)(1))
#define SynchronizationState_POST_INIT ((SynchronizationState)(2))

/** Possible warning types issued by validation. */
typedef uint8_t Warning;
#define Warning_UNKNOWN_NEW_RULES_ACTIVATED ((Warning)(0))
#define Warning_LARGE_WORK_INVALID_CHAIN ((Warning)(1))

/** Callback function types */

/**
 * Function signature for the global logging callback. All bitcoin kernel
 * internal logs will pass through this callback.
 */
typedef void (*LogCallback)(void* user_data, const char* message, size_t message_len);

/**
 * Function signature for freeing user data.
 */
typedef void (*DestroyCallback)(void* user_data);

/**
 * Function signatures for the kernel notifications.
 */
typedef void (*NotifyBlockTip)(void* user_data, SynchronizationState state, const BlockTreeEntry* entry, double verification_progress);
typedef void (*NotifyHeaderTip)(void* user_data, SynchronizationState state, int64_t height, int64_t timestamp, int presync);
typedef void (*NotifyProgress)(void* user_data, const char* title, size_t title_len, int progress_percent, int resume_possible);
typedef void (*NotifyWarningSet)(void* user_data, Warning warning, const char* message, size_t message_len);
typedef void (*NotifyWarningUnset)(void* user_data, Warning warning);
typedef void (*NotifyFlushError)(void* user_data, const char* message, size_t message_len);
typedef void (*NotifyFatalError)(void* user_data, const char* message, size_t message_len);

/**
 * Function signatures for the validation interface.
 */
typedef void (*ValidationInterfaceBlockChecked)(void* user_data, Block* block, const BlockValidationState* state);
typedef void (*ValidationInterfacePoWValidBlock)(void* user_data, Block* block, const BlockTreeEntry* entry);
typedef void (*ValidationInterfaceBlockConnected)(void* user_data, Block* block, const BlockTreeEntry* entry);
typedef void (*ValidationInterfaceBlockDisconnected)(void* user_data, Block* block, const BlockTreeEntry* entry);


/**
 * Whether a validated data structure is valid, invalid, or an error was
 * encountered during processing.
 */
typedef uint8_t ValidationMode;
#define ValidationMode_VALID ((ValidationMode)(0))
#define ValidationMode_INVALID ((ValidationMode)(1))
#define ValidationMode_INTERNAL_ERROR ((ValidationMode)(2))

/**
 * A granular "reason" why a block was invalid.
 */
typedef uint32_t BlockValidationResult;
#define BlockValidationResult_UNSET ((BlockValidationResult)(0))           //!< initial value. Block has not yet been rejected
#define BlockValidationResult_CONSENSUS ((BlockValidationResult)(1))       //!< invalid by consensus rules (excluding any below reasons)
#define BlockValidationResult_CACHED_INVALID ((BlockValidationResult)(2))  //!< this block was cached as being invalid and we didn't store the reason why
#define BlockValidationResult_INVALID_HEADER ((BlockValidationResult)(3))  //!< invalid proof of work or time too old
#define BlockValidationResult_MUTATED ((BlockValidationResult)(4))         //!< the block's data didn't match the data committed to by the PoW
#define BlockValidationResult_MISSING_PREV ((BlockValidationResult)(5))    //!< We don't have the previous block the checked one is built on
#define BlockValidationResult_INVALID_PREV ((BlockValidationResult)(6))    //!< A block this one builds on is invalid
#define BlockValidationResult_TIME_FUTURE ((BlockValidationResult)(7))     //!< block timestamp was > 2 hours in the future (or our clock is bad)
#define BlockValidationResult_HEADER_LOW_WORK ((BlockValidationResult)(8)) //!< the block header may be on a too-little-work chain

/**
 * Holds the validation interface callbacks. The user data pointer may be used
 * to point to user-defined structures to make processing the validation
 * callbacks easier. Note that these callbacks block any further validation
 * execution when they are called.
 */
typedef struct {
    void* user_data;                                         //!< Holds a user-defined opaque structure that is passed to the validation
                                                             //!< interface callbacks. If user_data_destroy is also defined ownership of the
                                                             //!< user_data is passed to the created context options and subsequently context.
    DestroyCallback user_data_destroy;                       //!< Frees the provided user data structure.
    ValidationInterfaceBlockChecked block_checked;           //!< Called when a new block has been fully validated. Contains the
                                                             //!< result of its validation.
    ValidationInterfacePoWValidBlock pow_valid_block;        //!< Called when a new block extends the header chain and has a valid transaction
                                                             //!< and segwit merkle root.
    ValidationInterfaceBlockConnected block_connected;       //!< Called when a block is valid and has now been connected to the best chain.
    ValidationInterfaceBlockDisconnected block_disconnected; //!< Called during a re-org when a block has been removed from the best chain.
} ValidationInterfaceCallbacks;

/**
 * A struct for holding the kernel notification callbacks. The user data
 * pointer may be used to point to user-defined structures to make processing
 * the notifications easier.
 *
 * If user_data_destroy is provided, the kernel will automatically call this
 * callback to clean up user_data when the notification interface object is destroyed.
 * If user_data_destroy is NULL, it is the user's responsibility to ensure that
 * the user_data outlives the kernel objects. Notifications can
 * occur even as kernel objects are deleted, so care has to be taken to ensure
 * safe unwinding.
 */
typedef struct {
    void* user_data;                   //!< Holds a user-defined opaque structure that is passed to the notification callbacks.
                                       //!< If user_data_destroy is also defined ownership of the user_data is passed to the
                                       //!< created context options and subsequently context.
    DestroyCallback user_data_destroy; //!< Frees the provided user data structure.
    NotifyBlockTip block_tip;          //!< The chain's tip was updated to the provided block entry.
    NotifyHeaderTip header_tip;        //!< A new best block header was added.
    NotifyProgress progress;           //!< Reports on current block synchronization progress.
    NotifyWarningSet warning_set;      //!< A warning issued by the kernel library during validation.
    NotifyWarningUnset warning_unset;  //!< A previous condition leading to the issuance of a warning is no longer given.
    NotifyFlushError flush_error;      //!< An error encountered when flushing data to disk.
    NotifyFatalError fatal_error;      //!< An unrecoverable system error encountered by the library.
} NotificationInterfaceCallbacks;

/**
 * A collection of logging categories that may be encountered by kernel code.
 */
typedef uint8_t LogCategory;
#define LogCategory_ALL ((LogCategory)(0))
#define LogCategory_BENCH ((LogCategory)(1))
#define LogCategory_BLOCKSTORAGE ((LogCategory)(2))
#define LogCategory_COINDB ((LogCategory)(3))
#define LogCategory_LEVELDB ((LogCategory)(4))
#define LogCategory_MEMPOOL ((LogCategory)(5))
#define LogCategory_PRUNE ((LogCategory)(6))
#define LogCategory_RAND ((LogCategory)(7))
#define LogCategory_REINDEX ((LogCategory)(8))
#define LogCategory_VALIDATION ((LogCategory)(9))
#define LogCategory_KERNEL ((LogCategory)(10))

/**
 * The level at which logs should be produced.
 */
typedef uint8_t LogLevel;
#define LogLevel_TRACE ((LogLevel)(0))
#define LogLevel_DEBUG ((LogLevel)(1))
#define LogLevel_INFO ((LogLevel)(2))

/**
 * Options controlling the format of log messages.
 *
 * Set fields as non-zero to indicate true.
 */
typedef struct {
    int log_timestamps;               //!< Prepend a timestamp to log messages.
    int log_time_micros;              //!< Log timestamps in microsecond precision.
    int log_threadnames;              //!< Prepend the name of the thread to log messages.
    int log_sourcelocations;          //!< Prepend the source location to log messages.
    int always_print_category_levels; //!< Prepend the log category and level to log messages.
} LoggingOptions;

/**
 * A collection of status codes that may be issued by the script verify function.
 */
typedef uint8_t ScriptVerifyStatus;
#define ScriptVerifyStatus_OK ((ScriptVerifyStatus)(0))
#define ScriptVerifyStatus_ERROR_INVALID_FLAGS_COMBINATION ((ScriptVerifyStatus)(1)) //!< The flags were combined in an invalid way.
#define ScriptVerifyStatus_ERROR_SPENT_OUTPUTS_REQUIRED ((ScriptVerifyStatus)(2))    //!< The taproot flag was set, so valid spent_outputs have to be provided.

/**
 * Script verification flags that may be composed with each other.
 */
typedef uint32_t ScriptVerificationFlags;
#define ScriptVerificationFlags_NONE ((ScriptVerificationFlags)(0))
#define ScriptVerificationFlags_P2SH ((ScriptVerificationFlags)(1U << 0))                 //!< evaluate P2SH (BIP16) subscripts
#define ScriptVerificationFlags_DERSIG ((ScriptVerificationFlags)(1U << 2))               //!< enforce strict DER (BIP66) compliance
#define ScriptVerificationFlags_NULLDUMMY ((ScriptVerificationFlags)(1U << 4))            //!< enforce NULLDUMMY (BIP147)
#define ScriptVerificationFlags_CHECKLOCKTIMEVERIFY ((ScriptVerificationFlags)(1U << 9))  //!< enable CHECKLOCKTIMEVERIFY (BIP65)
#define ScriptVerificationFlags_CHECKSEQUENCEVERIFY ((ScriptVerificationFlags)(1U << 10)) //!< enable CHECKSEQUENCEVERIFY (BIP112)
#define ScriptVerificationFlags_WITNESS ((ScriptVerificationFlags)(1U << 11))             //!< enable WITNESS (BIP141)
#define ScriptVerificationFlags_TAPROOT ((ScriptVerificationFlags)(1U << 17))             //!< enable TAPROOT (BIPs 341 & 342)
#define ScriptVerificationFlags_ALL ((ScriptVerificationFlags)(ScriptVerificationFlags_P2SH |                \
                                                               ScriptVerificationFlags_DERSIG |              \
                                                               ScriptVerificationFlags_NULLDUMMY |           \
                                                               ScriptVerificationFlags_CHECKLOCKTIMEVERIFY | \
                                                               ScriptVerificationFlags_CHECKSEQUENCEVERIFY | \
                                                               ScriptVerificationFlags_WITNESS |             \
                                                               ScriptVerificationFlags_TAPROOT))

typedef uint8_t ChainType;
#define ChainType_MAINNET ((ChainType)(0))
#define ChainType_TESTNET ((ChainType)(1))
#define ChainType_TESTNET_4 ((ChainType)(2))
#define ChainType_SIGNET ((ChainType)(3))
#define ChainType_REGTEST ((ChainType)(4))

//////////////////////////////////////////////////////////////////////////////////////////

#include <btck/primitives.hpp>

int verify(
    ScriptPubkey script_pubkey,
    int64_t amount,
    Transaction tx_to,
    Range<TransactionOutput> spent_outputs,
    unsigned int input_index,
    ScriptVerificationFlags flags,
    ScriptVerifyStatus* status);

//////////////////////////////////////////////////////////////////////////////////////////


/** @name Logging
 * Logging-related functions.
 */
///@{

/**
 * @brief This disables the global internal logger. No log messages will be
 * buffered internally anymore once this is called and the buffer is cleared.
 * This function should only be called once and is not thread or re-entry safe.
 * Log messages will be buffered until this function is called, or a logging
 * connection is created. This must not be called while a logging connection
 * already exists.
 */
void logging_disable();

/**
 * @brief Set some options for the global internal logger. This changes global
 * settings and will override settings for all existing @ref
 * LoggingConnection instances.
 *
 * @param[in] options Sets formatting options of the log messages.
 */
void logging_set_options(const LoggingOptions options);

/**
 * @brief Set the log level of the global internal logger. This does not
 * enable the selected categories. Use @ref logging_enable_category to
 * start logging from a specific, or all categories. This changes a global
 * setting and will override settings for all existing
 * @ref LoggingConnection instances.
 *
 * @param[in] category If LogCategory_ALL is chosen, sets both the global fallback log level
 *                     used by all categories that don't have a specific level set, and also
 *                     sets the log level for messages logged with the LogCategory_ALL category itself.
 *                     For any other category, sets a category-specific log level that overrides
 *                     the global fallback for that category only.

 * @param[in] level    Log level at which the log category is set.
 */
void logging_set_level_category(LogCategory category, LogLevel level);

/**
 * @brief Enable a specific log category for the global internal logger. This
 * changes a global setting and will override settings for all existing @ref
 * LoggingConnection instances.
 *
 * @param[in] category If LogCategory_ALL is chosen, all categories will be enabled.
 */
void logging_enable_category(LogCategory category);

/**
 * @brief Disable a specific log category for the global internal logger. This
 * changes a global setting and will override settings for all existing @ref
 * LoggingConnection instances.
 *
 * @param[in] category If LogCategory_ALL is chosen, all categories will be disabled.
 */
void logging_disable_category(LogCategory category);

/**
 * @brief Start logging messages through the provided callback. Log messages
 * produced before this function is first called are buffered and on calling this
 * function are logged immediately.
 *
 * @param[in] log_callback               Non-null, function through which messages will be logged.
 * @param[in] user_data                  Nullable, holds a user-defined opaque structure. Is passed back
 *                                       to the user through the callback. If the user_data_destroy_callback
 *                                       is also defined it is assumed that ownership of the user_data is passed
 *                                       to the created logging connection.
 * @param[in] user_data_destroy_callback Nullable, function for freeing the user data.
 * @return                               A new kernel logging connection, or null on error.
 */
LoggingConnection* logging_connection_create(
    LogCallback log_callback,
    void* user_data,
    DestroyCallback user_data_destroy_callback);

/**
 * Stop logging and destroy the logging connection.
 */
void logging_connection_destroy(LoggingConnection* logging_connection);

///@}

/** @name ChainParameters
 * Functions for working with chain parameters.
 */
///@{

/**
 * @brief Creates a chain parameters struct with default parameters based on the
 * passed in chain type.
 *
 * @param[in] chain_type Controls the chain parameters type created.
 * @return               An allocated chain parameters opaque struct.
 */
ChainParameters* chain_parameters_create(
    const ChainType chain_type);

/**
 * Copy the chain parameters.
 */
ChainParameters* chain_parameters_copy(
    const ChainParameters* chain_parameters);

/**
 * Destroy the chain parameters.
 */
void chain_parameters_destroy(ChainParameters* chain_parameters);

///@}

/** @name ContextOptions
 * Functions for working with context options.
 */
///@{

/**
 * Creates an empty context options.
 */
ContextOptions* context_options_create();

/**
 * @brief Sets the chain params for the context options. The context created
 * with the options will be configured for these chain parameters.
 *
 * @param[in] context_options  Non-null, previously created by @ref context_options_create.
 * @param[in] chain_parameters Is set to the context options.
 */
void context_options_set_chainparams(
    ContextOptions* context_options,
    const ChainParameters* chain_parameters);

/**
 * @brief Set the kernel notifications for the context options. The context
 * created with the options will be configured with these notifications.
 *
 * @param[in] context_options Non-null, previously created by @ref context_options_create.
 * @param[in] notifications   Is set to the context options.
 */
void context_options_set_notifications(
    ContextOptions* context_options,
    NotificationInterfaceCallbacks notifications);

/**
 * @brief Set the validation interface callbacks for the context options. The
 * context created with the options will be configured for these validation
 * interface callbacks. The callbacks will then be triggered from validation
 * events issued by the chainstate manager created from the same context.
 *
 * @param[in] context_options                Non-null, previously created with context_options_create.
 * @param[in] validation_interface_callbacks The callbacks used for passing validation information to the
 *                                           user.
 */
void context_options_set_validation_interface(
    ContextOptions* context_options,
    ValidationInterfaceCallbacks validation_interface_callbacks);

/**
 * Destroy the context options.
 */
void context_options_destroy(ContextOptions* context_options);

///@}

/** @name Context
 * Functions for working with contexts.
 */
///@{

/**
 * @brief Create a new kernel context. If the options have not been previously
 * set, their corresponding fields will be initialized to default values; the
 * context will assume mainnet chain parameters and won't attempt to call the
 * kernel notification callbacks.
 *
 * @param[in] context_options Nullable, created by @ref context_options_create.
 * @return                    The allocated context, or null on error.
 */
Context* context_create(
    const ContextOptions* context_options);

/**
 * Copy the context.
 */
Context* context_copy(
    const Context* context);

/**
 * @brief Interrupt can be used to halt long-running validation functions like
 * when reindexing, importing or processing blocks.
 *
 * @param[in] context  Non-null.
 * @return             0 if the interrupt was successful, non-zero otherwise.
 */
int context_interrupt(
    Context* context);

/**
 * Destroy the context.
 */
void context_destroy(Context* context);

///@}

/** @name BlockTreeEntry
 * Functions for working with block tree entries.
 */
///@{

/**
 * @brief Returns the previous block tree entry in the tree, or null if the current
 * block tree entry is the genesis block.
 *
 * @param[in] block_tree_entry Non-null.
 * @return                     The previous block tree entry, or null on error or if the current block tree entry is the genesis block.
 */
const BlockTreeEntry* block_tree_entry_get_previous(
    const BlockTreeEntry* block_tree_entry);

/**
 * @brief Return the height of a certain block tree entry.
 *
 * @param[in] block_tree_entry Non-null.
 * @return                     The block height.
 */
int32_t block_tree_entry_get_height(
    const BlockTreeEntry* block_tree_entry);

/**
 * @brief Return the block hash associated with a block tree entry.
 *
 * @param[in] block_tree_entry Non-null.
 * @return                     The block hash.
 */
const BlockHash* block_tree_entry_get_block_hash(
    const BlockTreeEntry* block_tree_entry);

/**
 * @brief Check if two block tree entries are equal. Two block tree entries are equal when they
 * point to the same block.
 *
 * @param[in] entry1 Non-null.
 * @param[in] entry2 Non-null.
 * @return           1 if the block tree entries are equal, 0 otherwise.
 */
int block_tree_entry_equals(
    const BlockTreeEntry* entry1, const BlockTreeEntry* entry2);

///@}

/** @name ChainstateManagerOptions
 * Functions for working with chainstate manager options.
 */
///@{

/**
 * @brief Create options for the chainstate manager.
 *
 * @param[in] context          Non-null, the created options and through it the chainstate manager will
 *                             associate with this kernel context for the duration of their lifetimes.
 * @param[in] data_directory   Non-null, non-empty path string of the directory containing the
 *                             chainstate data. If the directory does not exist yet, it will be
 *                             created.
 * @param[in] blocks_directory Non-null, non-empty path string of the directory containing the block
 *                             data. If the directory does not exist yet, it will be created.
 * @return                     The allocated chainstate manager options, or null on error.
 */
ChainstateManagerOptions* chainstate_manager_options_create(
    const Context* context,
    const char* data_directory,
    size_t data_directory_len,
    const char* blocks_directory,
    size_t blocks_directory_len);

/**
 * @brief Set the number of available worker threads used during validation.
 *
 * @param[in] chainstate_manager_options Non-null, options to be set.
 * @param[in] worker_threads             The number of worker threads that should be spawned in the thread pool
 *                                       used for validation. When set to 0 no parallel verification is done.
 *                                       The value range is clamped internally between 0 and 15.
 */
void chainstate_manager_options_set_worker_threads_num(
    ChainstateManagerOptions* chainstate_manager_options,
    int worker_threads);

/**
 * @brief Sets wipe db in the options. In combination with calling
 * @ref chainstate_manager_import_blocks this triggers either a full reindex,
 * or a reindex of just the chainstate database.
 *
 * @param[in] chainstate_manager_options Non-null, created by @ref chainstate_manager_options_create.
 * @param[in] wipe_block_tree_db         Set wipe block tree db. Should only be 1 if wipe_chainstate_db is 1 too.
 * @param[in] wipe_chainstate_db         Set wipe chainstate db.
 * @return                               0 if the set was successful, non-zero if the set failed.
 */
int chainstate_manager_options_set_wipe_dbs(
    ChainstateManagerOptions* chainstate_manager_options,
    int wipe_block_tree_db,
    int wipe_chainstate_db);

/**
 * @brief Sets block tree db in memory in the options.
 *
 * @param[in] chainstate_manager_options   Non-null, created by @ref chainstate_manager_options_create.
 * @param[in] block_tree_db_in_memory      Set block tree db in memory.
 */
void chainstate_manager_options_update_block_tree_db_in_memory(
    ChainstateManagerOptions* chainstate_manager_options,
    int block_tree_db_in_memory);

/**
 * @brief Sets chainstate db in memory in the options.
 *
 * @param[in] chainstate_manager_options Non-null, created by @ref chainstate_manager_options_create.
 * @param[in] chainstate_db_in_memory    Set chainstate db in memory.
 */
void chainstate_manager_options_update_chainstate_db_in_memory(
    ChainstateManagerOptions* chainstate_manager_options,
    int chainstate_db_in_memory);

/**
 * Destroy the chainstate manager options.
 */
void chainstate_manager_options_destroy(ChainstateManagerOptions* chainstate_manager_options);

///@}

/** @name ChainstateManager
 * Functions for chainstate management.
 */
///@{

/**
 * @brief Create a chainstate manager. This is the main object for many
 * validation tasks as well as for retrieving data from the chain and
 * interacting with its chainstate and indexes.
 *
 * @param[in] chainstate_manager_options Non-null, created by @ref chainstate_manager_options_create.
 * @return                               The allocated chainstate manager, or null on error.
 */
ChainstateManager* chainstate_manager_create(
    const ChainstateManagerOptions* chainstate_manager_options);

/**
 * @brief Triggers the start of a reindex if the wipe options were previously
 * set for the chainstate manager. Can also import an array of existing block
 * files selected by the user.
 *
 * @param[in] chainstate_manager        Non-null.
 * @param[in] block_file_paths_data     Nullable, array of block files described by their full filesystem paths.
 * @param[in] block_file_paths_lens     Nullable, array containing the lengths of each of the paths.
 * @param[in] block_file_paths_data_len Length of the block_file_paths_data and block_file_paths_len arrays.
 * @return                              0 if the import blocks call was completed successfully, non-zero otherwise.
 */
int chainstate_manager_import_blocks(
    ChainstateManager* chainstate_manager,
    const char** block_file_paths_data, size_t* block_file_paths_lens,
    size_t block_file_paths_data_len);

/**
 * @brief Process and validate the passed in block with the chainstate
 * manager. Processing first does checks on the block, and if these passed,
 * saves it to disk. It then validates the block against the utxo set. If it is
 * valid, the chain is extended with it. The return value is not indicative of
 * the block's validity. Detailed information on the validity of the block can
 * be retrieved by registering the `block_checked` callback in the validation
 * interface.
 *
 * @param[in] chainstate_manager Non-null.
 * @param[in] block              Non-null, block to be validated.
 *
 * @param[out] new_block         Nullable, will be set to 1 if this block was not processed before. Note that this means it
 *                               might also not be 1 if processing was attempted before, but the block was found invalid
 *                               before its data was persisted.
 * @return                       0 if processing the block was successful. Will also return 0 for valid, but duplicate blocks.
 */
int chainstate_manager_process_block(
    ChainstateManager* chainstate_manager,
    const Block* block,
    int* new_block);

/**
 * @brief Returns the best known currently active chain. Its lifetime is
 * dependent on the chainstate manager. It can be thought of as a view on a
 * vector of block tree entries that form the best chain. The returned chain
 * reference always points to the currently active best chain. However, state
 * transitions within the chainstate manager (e.g., processing blocks) will
 * update the chain's contents. Data retrieved from this chain is only
 * consistent up to the point when new data is processed in the chainstate
 * manager. It is the user's responsibility to guard against these
 * inconsistencies.
 *
 * @param[in] chainstate_manager Non-null.
 * @return                       The chain.
 */
const Chain* chainstate_manager_get_active_chain(
    const ChainstateManager* chainstate_manager);

/**
 * @brief Retrieve a block tree entry by its block hash.
 *
 * @param[in] chainstate_manager Non-null.
 * @param[in] block_hash         Non-null.
 * @return                       The block tree entry of the block with the passed in hash, or null if
 *                               the block hash is not found.
 */
const BlockTreeEntry* chainstate_manager_get_block_tree_entry_by_hash(
    const ChainstateManager* chainstate_manager,
    const BlockHash* block_hash);

/**
 * Destroy the chainstate manager.
 */
void chainstate_manager_destroy(ChainstateManager* chainstate_manager);

Block* block_read(
    const ChainstateManager* chainstate_manager,
    const BlockTreeEntry* block_tree_entry);

///@}


/** @name BlockValidationState
 * Functions for working with block validation states.
 */
///@{

/**
 * Returns the validation mode from an opaque block validation state pointer.
 */
ValidationMode block_validation_state_get_validation_mode(
    const BlockValidationState* block_validation_state);

/**
 * Returns the validation result from an opaque block validation state pointer.
 */
BlockValidationResult block_validation_state_get_block_validation_result(
    const BlockValidationState* block_validation_state);

///@}

/** @name Chain
 * Functions for working with the chain
 */
///@{

/**
 * @brief Return the height of the tip of the chain.
 *
 * @param[in] chain Non-null.
 * @return          The current height.
 */
int32_t chain_get_height(
    const Chain* chain);

/**
 * @brief Retrieve a block tree entry by its height in the currently active chain.
 * Once retrieved there is no guarantee that it remains in the active chain.
 *
 * @param[in] chain        Non-null.
 * @param[in] block_height Height in the chain of the to be retrieved block tree entry.
 * @return                 The block tree entry at a certain height in the currently active chain, or null
 *                         if the height is out of bounds.
 */
const BlockTreeEntry* chain_get_by_height(
    const Chain* chain,
    int block_height);

/**
 * @brief Return true if the passed in chain contains the block tree entry.
 *
 * @param[in] chain            Non-null.
 * @param[in] block_tree_entry Non-null.
 * @return                     1 if the block_tree_entry is in the chain, 0 otherwise.
 *
 */
int chain_contains(
    const Chain* chain,
    const BlockTreeEntry* block_tree_entry);

///@}

/** @name BlockSpentOutputs
 * Functions for working with block spent outputs.
 */
///@{

/**
 * @brief Reads the block spent coins data the passed in block tree entry points to from
 * disk and returns it.
 *
 * @param[in] chainstate_manager Non-null.
 * @param[in] block_tree_entry   Non-null.
 * @return                       The read out block spent outputs, or null on error.
 */
BlockSpentOutputs* block_spent_outputs_read(
    const ChainstateManager* chainstate_manager,
    const BlockTreeEntry* block_tree_entry);

/**
 * @brief Copy a block's spent outputs.
 *
 * @param[in] block_spent_outputs Non-null.
 * @return                        The copied block spent outputs.
 */
BlockSpentOutputs* block_spent_outputs_copy(
    const BlockSpentOutputs* block_spent_outputs);

/**
 * @brief Returns the number of transaction spent outputs whose data is contained in
 * block spent outputs.
 *
 * @param[in] block_spent_outputs Non-null.
 * @return                        The number of transaction spent outputs data in the block spent outputs.
 */
size_t block_spent_outputs_count(
    const BlockSpentOutputs* block_spent_outputs);

/**
 * @brief Returns a transaction spent outputs contained in the block spent
 * outputs at a certain index. The returned pointer is unowned and only valid
 * for the lifetime of block_spent_outputs.
 *
 * @param[in] block_spent_outputs             Non-null.
 * @param[in] transaction_spent_outputs_index The index of the transaction spent outputs within the block spent outputs.
 * @return                                    A transaction spent outputs pointer.
 */
const TransactionSpentOutputs* block_spent_outputs_get_transaction_spent_outputs_at(
    const BlockSpentOutputs* block_spent_outputs,
    size_t transaction_spent_outputs_index);

/**
 * Destroy the block spent outputs.
 */
void block_spent_outputs_destroy(BlockSpentOutputs* block_spent_outputs);

///@}

/** @name TransactionSpentOutputs
 * Functions for working with the spent coins of a transaction
 */
///@{

/**
 * @brief Copy a transaction's spent outputs.
 *
 * @param[in] transaction_spent_outputs Non-null.
 * @return                              The copied transaction spent outputs.
 */
TransactionSpentOutputs* transaction_spent_outputs_copy(
    const TransactionSpentOutputs* transaction_spent_outputs);

/**
 * @brief Returns the number of previous transaction outputs contained in the
 * transaction spent outputs data.
 *
 * @param[in] transaction_spent_outputs Non-null
 * @return                              The number of spent transaction outputs for the transaction.
 */
size_t transaction_spent_outputs_count(
    const TransactionSpentOutputs* transaction_spent_outputs);

/**
 * @brief Returns a coin contained in the transaction spent outputs at a
 * certain index. The returned pointer is unowned and only valid for the
 * lifetime of transaction_spent_outputs.
 *
 * @param[in] transaction_spent_outputs Non-null.
 * @param[in] coin_index                The index of the to be retrieved coin within the
 *                                      transaction spent outputs.
 * @return                              A coin pointer.
 */
const Coin* transaction_spent_outputs_get_coin_at(
    const TransactionSpentOutputs* transaction_spent_outputs,
    size_t coin_index);

/**
 * Destroy the transaction spent outputs.
 */
void transaction_spent_outputs_destroy(TransactionSpentOutputs* transaction_spent_outputs);

///@}


///@}

/** @name Coin
 * Functions for working with coins.
 */
///@{

/**
 * @brief Copy a coin.
 *
 * @param[in] coin Non-null.
 * @return         The copied coin.
 */
Coin* coin_copy(
    const Coin* coin);

/**
 * @brief Returns the block height where the transaction that
 * created this coin was included in.
 *
 * @param[in] coin Non-null.
 * @return         The block height of the coin.
 */
uint32_t coin_confirmation_height(
    const Coin* coin);

/**
 * @brief Returns whether the containing transaction was a coinbase.
 *
 * @param[in] coin Non-null.
 * @return         1 if the coin is a coinbase coin, 0 otherwise.
 */
int coin_is_coinbase(
    const Coin* coin);

/**
 * @brief Return the transaction output of a coin. The returned pointer is
 * unowned and only valid for the lifetime of the coin.
 *
 * @param[in] coin Non-null.
 * @return         A transaction output pointer.
 */
const TransactionOutput* coin_get_output(
    const Coin* coin);

/**
 * Destroy the coin.
 */
void coin_destroy(Coin* coin);

///@}

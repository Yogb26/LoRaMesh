/******************************************************************************
 *
 *  LoRaMesh V4
 *
 *  File        : LoRaMeshV4.h
 *  Description : Umbrella header for LoRaMesh V4 library.
 *
 ******************************************************************************/

#pragma once

#define LORAMESH_V4 1
#define LORAMESH_VERSION_MAJOR 4
#define LORAMESH_VERSION_MINOR 0
#define LORAMESH_VERSION_PATCH 0
#define LORAMESH_VERSION_STRING "4.0.0"

// ---------------------------------------------------------------------------
// Base utilities
// ---------------------------------------------------------------------------
#include "loramesh/base/Assert.h"
#include "loramesh/base/BufferView.h"
#include "loramesh/base/Error.h"
#include "loramesh/base/FixedQueue.h"
#include "loramesh/base/FixedVector.h"
#include "loramesh/base/Flags.h"
#include "loramesh/base/Result.h"
#include "loramesh/base/Span.h"
#include "loramesh/base/Time.h"
#include "loramesh/base/Types.h"

// Identity (V4 Base layer)
#include "loramesh/base/DeviceID.h"
#include "loramesh/base/DeviceIdentity.h"
#include "loramesh/base/IPv4Address.h"
#include "loramesh/base/IPv6Address.h"
#include "loramesh/base/MACAddress.h"
#include "loramesh/base/UUID.h"

// Compatibility shim (maps to utils layer)
#include "loramesh/error/Error.h"
#include "loramesh/error/Result.h"

// Version & build info (utils layer — canonical for V4)
#include "loramesh/utils/Version.h"
#include "loramesh/utils/BuildInfo.h"
#include "loramesh/utils/Platform.h"

// ---------------------------------------------------------------------------
// Configuration
// ---------------------------------------------------------------------------
#include "loramesh/config/DeviceConfig.h"
#include "loramesh/config/JsonConfigParser.h"
#include "loramesh/config/SDKConfig.h"

// ---------------------------------------------------------------------------
// Packet and framing
// ---------------------------------------------------------------------------
#include "loramesh/packet/Packet.h"
#include "loramesh/packet/PacketView.h"
#include "loramesh/packet/PacketReader.h"
#include "loramesh/packet/PacketWriter.h"
#include "loramesh/frame/FrameTypes.h"
#include "loramesh/frame/FrameEncoder.h"
#include "loramesh/frame/FrameDecoder.h"
#include "loramesh/frame/FrameChecksum.h"

// ---------------------------------------------------------------------------
// Transport bridge (BLE -> E22 -> ESP-NOW)
// ---------------------------------------------------------------------------
#include "loramesh/bridge/BridgeTypes.h"
#include "loramesh/bridge/IDataChannel.h"
#include "loramesh/bridge/TransportBridge.h"

// ---------------------------------------------------------------------------
// Transport core
// ---------------------------------------------------------------------------
#include "loramesh/transport/core/ITransport.h"
#include "loramesh/transport/core/TransportBase.h"
#include "loramesh/transport/core/TransportConfig.h"
#include "loramesh/transport/core/TransportObserver.h"
#include "loramesh/transport/core/TransportManager.h"

// ---------------------------------------------------------------------------
// Mesh
// ---------------------------------------------------------------------------
#include "loramesh/mesh/MeshConfig.h"
#include "loramesh/mesh/MeshPacket.h"
#include "loramesh/mesh/MeshManager.h"
#include "loramesh/mesh/MeshTransportAdapter.h"

// ---------------------------------------------------------------------------
// Application layer
// ---------------------------------------------------------------------------
#include "loramesh/application/IApplication.h"
#include "loramesh/application/ApplicationBase.h"
#include "loramesh/application/ApplicationManager.h"
#include "loramesh/application/Scheduler.h"
#include "loramesh/application/MessageDispatcher.h"
#include "loramesh/application/CommandRegistry.h"
#include "loramesh/application/ServiceLocator.h"
#include "loramesh/application/HeartbeatService.h"
#include "loramesh/application/DiagnosticsService.h"
#include "loramesh/application/OTAService.h"

// ---------------------------------------------------------------------------
// Security, I/O, events, logging
// ---------------------------------------------------------------------------
#include "loramesh/security/SecurityCrypto.h"
#include "loramesh/security/SecurityManager.h"
#include "loramesh/io/IReadChannel.h"
#include "loramesh/io/IWriteChannel.h"
#include "loramesh/io/IByteChannel.h"
#include "loramesh/io/IStream.h"
#include "loramesh/event/EventObserver.h"
#include "loramesh/logger/LogSink.h"

// ---------------------------------------------------------------------------
// Drivers
// ---------------------------------------------------------------------------
#include "loramesh/drivers/core/IDriver.h"
#include "loramesh/drivers/core/DriverBase.h"

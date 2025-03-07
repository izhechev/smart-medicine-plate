using System.Text;
using CoAPNet;
using CoAPNet.Client;
using CoAPNet.Dtls.Client;
using Org.BouncyCastle.Security;
using Org.BouncyCastle.Tls;
using Org.BouncyCastle.Tls.Crypto.Impl.BC;
using SmartMedicine.CoAPClient;

const string host = "localhost";
const ushort port = Coap.PortDTLS;
BasicTlsPskIdentity identity = new("user", "password"u8.ToArray());

// Create a cancellation token that cancels after 1 minute
CancellationTokenSource cancellationTokenSource = new(TimeSpan.FromMinutes(1));

// Create a new client using a DTLS endpoint with the remote host and Identity
using CoapClient client = new(new CoapDtlsClientEndPoint(host, port, new SmartMedicinePskDtlsClient(identity)));
            
// Create a simple GET request
CoapMessage message = new()
{
    Code = CoapMessageCode.Get,
    Type = CoapMessageType.Confirmable,
};

// Get the /hello resource from localhost.
message.SetUri($"coaps://{host}:{port}/hello");
message.Payload = "Hello, World!"u8.ToArray();

Console.WriteLine($"Sending a {message.Code} {message.GetUri().GetComponents(UriComponents.PathAndQuery, UriFormat.Unescaped)} request");
await client.SendAsync(message, cancellationTokenSource.Token);

// Wait for the server to respond.
CoapReceiveResult? response = await client.ReceiveAsync(cancellationTokenSource.Token);

// Output our response
Console.WriteLine($"Received a response from {response.Endpoint}\n{Encoding.UTF8.GetString(response.Message.Payload)}");

namespace SmartMedicine.CoAPClient
{
    internal class SmartMedicinePskDtlsClient(TlsPskIdentity pskIdentity)
        : PskTlsClient(new BcTlsCrypto(new SecureRandom()), pskIdentity)
    {
        public override int GetHandshakeTimeoutMillis()
        {
            return 30000;
        }

        public override ProtocolVersion[] GetProtocolVersions()
        {
            return ProtocolVersion.DTLSv12.DownTo(ProtocolVersion.DTLSv10);
        }

        protected override byte[] GetNewConnectionID()
        {
            return Array.Empty<byte>();
        }
    }
}
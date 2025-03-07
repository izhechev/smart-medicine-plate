import { Title, Card, Text } from "@mantine/core";
import "../styles/home.css";

function App() {
  return (
    <>
    <Title>Home</Title>
    <div id='containingDiv'>
        <div id='div1' style={{ minWidth: '280px'}}>
            <Card withBorder radius='md' shadow='md'>
                <Text weight={500}>Connected plates viewer</Text>
                <Text color='dimmed'>The connected plates viewer allows users to track the connected plates. Dashboards can be shown that display live or historical data of a plate. It is also possible to keep track of a batch of plates. This tool can also integrate with the Cyber Physical Factory. This tool has been made for Ericsson for the Connected Plates/Smart Medicine project.</Text>
            </Card>
        </div>
        <div id='div2' style={{ minWidth: '280px'}}>
            <Card withBorder radius='md' shadow='md'>
                <Text weight={500}>Getting started</Text>
                <Text color='dimmed'>To get started make sure the complete backend is running. This includes: the database, the backend and the MQTT broker. Ensure the backend is working fine. Next go to all plates. Click on: 'Add a new plate' and follow the prompts. Congrats! You have just added your first connected plate! In case problems occur please contact the system administrator.</Text>
            </Card>
        </div>
    </div>
    </>
  );
}

export default App;

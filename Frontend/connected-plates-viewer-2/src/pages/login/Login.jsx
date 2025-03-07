import {Paper, Center, Image, TextInput, Group, Button, Alert} from "@mantine/core";
import {useForm} from "@mantine/form";
import {useNavigate} from "react-router-dom";
import './login.css';
import {postAuth} from "../../api/authApi.js";
import {IconInfoCircle} from "@tabler/icons-react";
import {useState} from "react";
import {jwtDecode} from "jwt-decode";

const Login = () => {
    const navigate = useNavigate();

    const [showAlert, setShowAlert] = useState(false);
    const [alertMessage, setAlertMessage] = useState("");

    const form = useForm({
        name: "Login",
    })

    async function handleSubmit(values) {
        const response = await postAuth(values.username, values.password);
        console.log(response);
        if(response.ok) {
            let responseData = await response.json();
            let decodedJwt = jwtDecode(responseData.accessToken);
            console.log(decodedJwt);


            navigate("/");
            return;
        }

        if(response.status === 401) {
            setAlertMessage("There was no user found with those credentials. Please try again or contact your system administrator.")
            setShowAlert(true);
        }
    }

    return (
        <Center className="loginBackground" h="100%">
            <Paper className="loginPaper" shadow="xl" p={30} withBorder>
                <Image src="assets/EricssonLogoBlack.png"/>
                <h1>Login</h1>
                {showAlert && <Alert variant="filled" color="red" title="Error" icon={<IconInfoCircle/>}>{alertMessage}</Alert>}
                <form onSubmit={form.onSubmit((values) => handleSubmit(values))}>
                    <TextInput
                        label="Username"
                        placeholder="Enter username"
                        {...form.getInputProps('username')}
                    />

                    <TextInput
                        label="Password"
                        placeholder="Enter password"
                        type="Password"
                        {...form.getInputProps('password')}
                    />

                    <Group justify="flex-end" mt="md">
                        <Button type="submit">Submit</Button>
                    </Group>
                </form>
            </Paper>
        </Center>
    );
};

export default Login;
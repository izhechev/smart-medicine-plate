import { useNavigate } from "react-router-dom";
import { useContext } from "react";
import AuthContext from "../context/AuthProvider";

const Logout = () => {

    const { setAuth } = useContext(AuthContext);
    const navigate = useNavigate();

    const logout = async () => {
        setAuth({});
        navigate('/');
    }

    const back = async () => {
        navigate(-1);
    }

    return (
        <article style={{ padding: "50px" }}>
            <h1>Are you sure you want to log out?</h1>
            <div className="flexGrow">
                <button onClick={back} style={{marginRight: "10px"}}>No</button>
                <button onClick={logout} style={{marginLeft: "10px"}}>Yes</button>
            </div>
        </article>
    )
}

export default Logout
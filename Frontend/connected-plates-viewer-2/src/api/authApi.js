
const baseUrl = import.meta.env.VITE_BASEURL_API
export async function postAuth(username, password) {
    return await fetch(baseUrl + "auth", {
        method: "POST",
        headers: {
            "Content-Type": "application/json"
        },
        body: JSON.stringify({
            "user": username,
            "pwd": password
        })
    });
}
const usersDB = require('../database/dbUsers.cjs');

const handleLogout = async (req, res) => {
    const cookies = req.cookies;
    if (!cookies?.jwt) return res.sendStatus(204);
    const refreshToken = cookies.jwt;

    const foundUser = await usersDB.getUserByToken(refreshToken);
    if (!foundUser) {
        res.clearCookie('jwt', { httpOnly: true, sameSite: 'None', secure: true }); //should be set to secure: true in production
        return res.sendStatus(204);
    }
    foundUser.refreshToken = "";
    usersDB.updateUser(foundUser);

    res.clearCookie('jwt', { httpOnly: true, sameSite: 'None', secure: true }); //should be set to secure: true in production
    res.sendStatus(204);
}

module.exports = { handleLogout }
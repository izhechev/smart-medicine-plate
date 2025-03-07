import { Inter } from "next/font/google";
import "../globals.css";
import { NavBar } from "../_components/NarBar";
import { useAuth } from "../_lib/auth";
import { usePathname } from "next/navigation";

const inter = Inter({ subsets: ["latin"] });

export default async function RootLayout(props: any) {
  const auth = useAuth();
  const user = await auth.getUser();

  return (
    <html lang="en" data-theme="light">
      <body className={inter.className}>
        <NavBar user={user} />
        {props.children}
      </body>
    </html>
  );
}
